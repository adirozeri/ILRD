#include "nbd.hpp"

#include <linux/nbd.h>
#include <netinet/in.h>   /* ntohl / htonl */
#include <sys/ioctl.h>
#include <sys/socket.h>
#include <fcntl.h>
#include <unistd.h>
#include <signal.h>
#include <cstdlib>
#include <cstdio>
#include <cstring>
#include <cassert>
#include <cerrno>

namespace ilrd
{

namespace detail
{

/* ntohll / htonll: convert 64-bit values between host and network order. */
static uint64_t Ntohll(uint64_t a)
{
#ifdef WORDS_BIGENDIAN
    return a;
#else
    uint32_t lo = uint32_t(a & 0xffffffff);
    uint32_t hi = uint32_t(a >> 32u);
    lo = ntohl(lo);
    hi = ntohl(hi);
    return (uint64_t(lo) << 32u) | hi;
#endif
}

static void ReadAll(int fd, char* buf, size_t count)
{
    while (count > 0)
    {
        ssize_t n = read(fd, buf, count);
        assert(n > 0);
        buf   += n;
        count -= size_t(n);
    }
}

static void WriteAll(int fd, const char* buf, size_t count)
{
    while (count > 0)
    {
        ssize_t n = write(fd, buf, count);
        assert(n > 0);
        buf   += n;
        count -= size_t(n);
    }
}

/*
 * Stored by Init() so the signal handler can issue NBD_DISCONNECT.
 * Only one nbd device per process is supported.
 */
static int g_nbd_fd = -1;

static void DisconnectNbd(int /*sig*/)
{
    if (g_nbd_fd != -1)
    {
        ioctl(g_nbd_fd, NBD_DISCONNECT);
        g_nbd_fd = -1;
    }
}

} /* namespace detail */

int NBD::Init(const char* dev_path, uint64_t size_bytes)
{
    int sp[2] = {-1, -1};
    int nbd = -1;
    int flags = 0;
    pid_t pid = 0;
    struct sigaction act;

    assert(dev_path);

    if (socketpair(AF_UNIX, SOCK_STREAM, 0, sp) != 0)
    {
        perror("socketpair");
        return -1;
    }

    nbd = open(dev_path, O_RDWR);
    if (nbd == -1)
    {
        fprintf(stderr, "open(%s): %s\n", dev_path, strerror(errno));
        return -1;
    }

    if (ioctl(nbd, NBD_SET_SIZE, size_bytes) == -1)
    {
        perror("NBD_SET_SIZE");
        return -1;
    }

    if (ioctl(nbd, NBD_CLEAR_SOCK) == -1)
    {
        perror("NBD_CLEAR_SOCK");
        return -1;
    }

    pid = fork();
    
    assert(pid != -1);

    if (0 == pid)
    {
        /* Child: block all signals, bind socket, run kernel loop. */
        sigset_t sigset;
        sigfillset(&sigset);
        sigprocmask(SIG_SETMASK, &sigset, NULL);

        close(sp[0]);

        if (ioctl(nbd, NBD_SET_SOCK, sp[1]) == -1)
        {
            perror("NBD_SET_SOCK");
            exit(EXIT_FAILURE);
        }

#if defined NBD_SET_FLAGS
#if defined NBD_FLAG_SEND_TRIM
        flags |= NBD_FLAG_SEND_TRIM;
#endif
#if defined NBD_FLAG_SEND_FLUSH
        flags |= NBD_FLAG_SEND_FLUSH;
#endif
        if (flags != 0 && ioctl(nbd, NBD_SET_FLAGS, flags) == -1)
        {
            perror("NBD_SET_FLAGS");
            exit(EXIT_FAILURE);
        }
#endif

        /* Blocks here until the device is disconnected. */
        if (ioctl(nbd, NBD_DO_IT) == -1)
        {
            perror("NBD_DO_IT");
        }

        ioctl(nbd, NBD_CLEAR_QUE);
        ioctl(nbd, NBD_CLEAR_SOCK);
        exit(EXIT_SUCCESS);
    }

    /* Parent: register signal handler to issue NBD_DISCONNECT on SIGINT/SIGTERM. */
    detail::g_nbd_fd = nbd;

    memset(&act, 0, sizeof(act));
    act.sa_handler = detail::DisconnectNbd;
    act.sa_flags   = SA_RESTART;
    sigemptyset(&act.sa_mask);
    sigaddset(&act.sa_mask, SIGINT);
    sigaddset(&act.sa_mask, SIGTERM);

    sigaction(SIGINT,  &act, NULL);
    sigaction(SIGTERM, &act, NULL);

    close(sp[1]);

    /*
     * sp[0] is the fd the parent reads requests from and writes replies to.
     * Register this fd in the Reactor.
     */
    return sp[0];
}

NbdRequest NBD::ReceiveRequest(int sk)
{
    struct nbd_request raw;
    NbdRequest req;

    memset(&req, 0, sizeof(req));

    detail::ReadAll(sk, reinterpret_cast<char*>(&raw), sizeof(raw));

    assert(ntohl(raw.magic) == NBD_REQUEST_MAGIC);

    req.cmd    = ntohl(raw.type);
    req.offset = detail::Ntohll(raw.from);
    req.length = ntohl(raw.len);
    memcpy(req.handle, raw.handle, sizeof(req.handle));
    req.write_data = NULL;

    if (req.cmd == NBD_CMD_WRITE)
    {
        req.write_data = new char[req.length];
        detail::ReadAll(sk, req.write_data, req.length);
    }

    return req;
}

void NBD::SendResponse(int         sk,
                       const char* handle,
                       uint32_t    error,
                       const char* data,
                       uint32_t    data_len)
{
    struct nbd_reply reply;

    assert(handle);

    reply.magic = htonl(NBD_REPLY_MAGIC);
    reply.error = htonl(error);
    memcpy(reply.handle, handle, sizeof(reply.handle));

    detail::WriteAll(sk, reinterpret_cast<const char*>(&reply), sizeof(reply));

    if (data && data_len > 0)
    {
        detail::WriteAll(sk, data, data_len);
    }
}

} /* namespace ilrd */
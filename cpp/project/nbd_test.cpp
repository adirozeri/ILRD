#include <cstdio>
#include <cstring>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <sys/socket.h>
#include <linux/nbd.h>
#include <signal.h>

int main()
{
    int sp[2] = {0, 0};
    int nbd = 0;

    socketpair(AF_UNIX, SOCK_STREAM, 0, sp);

    nbd = open("/dev/nbd5", O_RDWR);
    if (-1 == nbd)
    {
        perror("open");
        return 1;
    }

    ioctl(nbd, NBD_SET_BLKSIZE, 4096);
    ioctl(nbd, NBD_SET_SIZE, 12 * 1024 * 1024);
    ioctl(nbd, NBD_CLEAR_SOCK);

    pid_t pid = fork();
    if (0 == pid)
    {
        sigset_t sigset;
        sigfillset(&sigset);
        sigprocmask(SIG_SETMASK, &sigset, NULL);

        close(sp[0]);
        ioctl(nbd, NBD_SET_SOCK, sp[1]);
        ioctl(nbd, NBD_SET_FLAGS, 0);

        write(STDERR_FILENO, "child: entering NBD_DO_IT\n", 26);
        ioctl(nbd, NBD_DO_IT);
        write(STDERR_FILENO, "child: NBD_DO_IT returned\n", 26);
        _exit(0);
    }

    sleep(1);
    fprintf(stderr, "parent: device ready, sleeping 60s\n");
    close(sp[1]);
    close(nbd);
    sleep(60);
    return 0;
}
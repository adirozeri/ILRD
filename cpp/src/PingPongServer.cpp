#include <iostream>
#include <cstring>
#include <cstdlib>
#include <sys/socket.h>
#include <sys/select.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>
#include <coutno>

static const int PORT = 8080;
static const int MAX_ENTRIES = 64;
static const int TIMEOUT_SEC = 7;
static const int BUFFER_SIZE = 256;

enum FdType
{
    FD_TYPE_STDIN,
    FD_TYPE_TCP_LISTEN,
    FD_TYPE_UDP,
    FD_TYPE_TCP_CLIENT
};

struct FdEntry
{
    int fd;
    FdType type;
};

struct ServerData
{
    FdEntry entries[MAX_ENTRIES]; /* array of all monitored file descriptors */
    int numEntries;               /* current number of entries in array */
    fd_set masterSet;             /* bit set of fds for select() */
    int maxFd;                    /* highest fd value for select() nfds */
    bool running;                 /* server main loop flag */
};

static void SetNonBlocking(int fd)
{
    int flags = fcntl(fd, F_GETFL, 0);
    fcntl(fd, F_SETFL, flags | O_NONBLOCK);
}

static void AddEntry(ServerData* data, int fd, FdType type)
{
    SetNonBlocking(fd);
    FD_SET(fd, &data->masterSet);
    data->entries[data->numEntries].fd = fd;
    data->entries[data->numEntries].type = type;
    ++data->numEntries;
    
    if (fd > data->maxFd)
    {
        data->maxFd = fd;
    }
}

static void RemoveEntry(ServerData* data, int index)
{
    int fd = data->entries[index].fd;
    close(fd);
    FD_CLR(fd, &data->masterSet);
    data->entries[index] = data->entries[data->numEntries - 1];
    --data->numEntries;
}

static int CreateBoundSocket(int type, struct sockaddr_in* addr)
{
    int fd = socket(AF_INET, type, 0);
    
    if (-1 == fd)
    {
        std::cout << "File descriptor creation failed: " << strerror(errno) << std::endl;
        return -1;
    }
    
    int optval = 1;
    setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &optval, sizeof(optval));
    
    if (SOCK_DGRAM == type)
    {
        setsockopt(fd, SOL_SOCKET, SO_BROADCAST, &optval, sizeof(optval));
    }
    
    if (-1 == bind(fd, reinterpret_cast<struct sockaddr*>(addr), sizeof(*addr)))
    {
        close(fd);
        return -1;
    }
    
    return fd;
}

static void SendPong(int fd, struct sockaddr_in* addr, socklen_t addrLen)
{
    const char* response = "pong";
    
    if (NULL == addr)
    {
        send(fd, response, strlen(response), 0);
    }
    else
    {
        sendto(fd, response, strlen(response), 0,
               reinterpret_cast<struct sockaddr*>(addr), addrLen);
    }
    
    std::cout << "Sent: pong" << std::endl;
}

static void HandleStdin(ServerData* data)
{
    char buffer[BUFFER_SIZE];
    ssize_t bytes = read(STDIN_FILENO, buffer, sizeof(buffer) - 1);
    
    if (bytes <= 0)
    {
        return;
    }
    
    buffer[bytes] = '\0';
    if ('\n' == buffer[bytes - 1])
    {
        buffer[bytes - 1] = '\0';
    }
    
    if (0 == strcmp(buffer, "ping"))
    {
        std::cout << "pong" << std::endl;
    }
    else if (0 == strcmp(buffer, "quit"))
    {
        std::cout << "Server shutting down" << std::endl;
        data->running = false;
    }
}

static void HandleTcpListen(ServerData* data, int listenFd)
{
    struct sockaddr_in clientAddr;
    socklen_t clientLen;
    int newFd;
    
    while (true)
    {
        clientLen = sizeof(clientAddr);
        newFd = accept(listenFd, reinterpret_cast<struct sockaddr*>(&clientAddr), &clientLen);
        
        if (-1 == newFd)
        {
            break;
        }
        
        AddEntry(data, newFd, FD_TYPE_TCP_CLIENT);
        std::cout << "TCP client connected: " << inet_ntoa(clientAddr.sin_addr) << std::endl;
    }
}

static void HandleUdp(int udpFd)
{
    char buffer[BUFFER_SIZE];
    struct sockaddr_in clientAddr;
    socklen_t clientLen = sizeof(clientAddr);
    
    ssize_t bytes = recvfrom(udpFd, buffer, sizeof(buffer) - 1, 0,
                             reinterpret_cast<struct sockaddr*>(&clientAddr), &clientLen);
    
    if (bytes <= 0)
    {
        return;
    }
    
    buffer[bytes] = '\0';
    std::cout << "UDP received: " << buffer << std::endl;
    
    if (0 == strcmp(buffer, "ping"))
    {
        SendPong(udpFd, &clientAddr, clientLen);
    }
}

static bool HandleTcpClient(ServerData* data, int index)
{
    char buffer[BUFFER_SIZE];
    int fd = data->entries[index].fd;
    
    ssize_t bytes = recv(fd, buffer, sizeof(buffer) - 1, 0);
    
    if (0 > bytes)
    {
        if (EAGAIN == errno || EWOULDBLOCK == errno)
        {
            /* no data available yet, client still connected */
            return false;
        }
        
        /* error - client is being disconnect */
        std::cerr << "TCP recv error: " << strerror(errno) << std::endl;
        RemoveEntry(data, index);
        return true;
    }
    
    if (0 == bytes)
    {
        /* FIN received */
        std::cout << "TCP client disconnected" << std::endl;
        RemoveEntry(data, index);
        return true;
    }

    
    buffer[bytes] = '\0';
    std::cout << "TCP received: " << buffer << std::endl;
    
    if (0 == strcmp(buffer, "ping"))
    {
        SendPong(fd, NULL, 0);
    }
    
    return false;
}

int main()
{
    // ==================== Init Server ====================

    ServerData data;
    data.numEntries = 0;
    data.maxFd = 0;
    data.running = true;
    FD_ZERO(&data.masterSet);
        
    // ==================== CREATE MACHINE ADRESS ====================
    
    struct sockaddr_in serverAddr;
    memset(&serverAddr, 0, sizeof(serverAddr));
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(PORT);
    serverAddr.sin_addr.s_addr = htonl(INADDR_ANY);
    
    // ==================== Add DF for TCP ====================
    
    int tcpListenFd = CreateBoundSocket(SOCK_STREAM, &serverAddr);
    if (-1 == tcpListenFd)
    {
        std::cout << "TCP setup failed: " << strerror(errno) << std::endl;
        return 1;
    }
    listen(tcpListenFd, SOMAXCONN);
    AddEntry(&data, tcpListenFd, FD_TYPE_TCP_LISTEN);
    
    // ==================== Add DF for UDP ====================
    
    int udpFd = CreateBoundSocket(SOCK_DGRAM, &serverAddr);
    if (-1 == udpFd)
    {
        std::cout << "UDP setup failed: " << strerror(errno) << std::endl;
        return 1;
    }
    AddEntry(&data, udpFd, FD_TYPE_UDP);
    
    // ==================== Add FD for STDIN ====================

    AddEntry(&data, STDIN_FILENO, FD_TYPE_STDIN);

    // ==================== START Server ====================
    // ==================== START Server ====================
    // ==================== START Server ====================

    std::cout << "Server running on port " << PORT << std::endl;
    
    while (data.running)
    {
        fd_set readSet = data.masterSet;
        
        struct timeval timeout;
        timeout.tv_sec = TIMEOUT_SEC;
        timeout.tv_usec = 0;
        
        int ready = select(data.maxFd + 1, &readSet, NULL, NULL, &timeout);
        
        if (-1 == ready)
        {
            std::cout << "Select failed: " << strerror(errno) << std::endl;
            break;
        }
        
        if (0 == ready)
        {
            std::cout << "Timeout: nothing happened for " << TIMEOUT_SEC << " seconds" << std::endl;
            continue;
        }
        
        for (int i = 0; i < data.numEntries; ++i)
        {
            if (!FD_ISSET(data.entries[i].fd, &readSet))
            {
                continue;
            }
            
            switch (data.entries[i].type)
            {
                case FD_TYPE_STDIN:
                    HandleStdin(&data);
                    break;
                    
                case FD_TYPE_TCP_LISTEN:
                    HandleTcpListen(&data, data.entries[i].fd);
                    break;
                    
                case FD_TYPE_UDP:
                    HandleUdp(data.entries[i].fd);
                    break;
                    
                case FD_TYPE_TCP_CLIENT:
                    if (HandleTcpClient(&data, i))
                    {
                        --i;
                    }
                    break;
            }
        }
    }
    
    for (int i = 0; i < data.numEntries; ++i)
    {
        if (STDIN_FILENO != data.entries[i].fd)
        {
            close(data.entries[i].fd);
        }
    }
    
    return 0;
}
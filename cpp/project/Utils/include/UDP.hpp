#ifndef ILRD_RD175_SOCKET_HPP
#define ILRD_RD175_SOCKET_HPP

#include <sys/socket.h>   /* socket, bind, sendto, recvfrom */
#include <netinet/in.h>   /* sockaddr_in, INADDR_ANY */
#include <arpa/inet.h>    /* inet_pton, inet_ntop, htons */
#include <unistd.h>       /* close */
#include <cerrno>         /* errno */
#include <cstring>        /* memset, strlen, strerror */
#include <iostream>       /* cerr */

namespace ilrd
{

/* ==================== ASocket ==================== */

class ASocket
{
public:
    virtual ~ASocket() throw()
    {
        Close();
    }

    int GetSocket() const
    {
        return m_sockfd;
    }

    bool IsValid() const
    {
        return (-1 != m_sockfd);
    }

    void Close()
    {
        if (-1 != m_sockfd)
        {
            close(m_sockfd);
            m_sockfd = -1;
        }
    }

protected:
    ASocket(int socketType) : m_sockfd(socket(AF_INET, socketType, 0))
    {
        if (-1 == m_sockfd)
        {
            std::cerr << "socket() failed: " << strerror(errno) << std::endl;
        }
    }

    int Bind(uint16_t port)
    {
        struct sockaddr_in addr;
        memset(&addr, 0, sizeof(addr));
        addr.sin_family = AF_INET;
        addr.sin_port = htons(port);
        addr.sin_addr.s_addr = htonl(INADDR_ANY);

        int optval = 1;
        setsockopt(m_sockfd, SOL_SOCKET, SO_REUSEADDR, &optval, sizeof(optval));

        if (-1 == bind(m_sockfd, reinterpret_cast<struct sockaddr*>(&addr), sizeof(addr)))
        {
            std::cerr << "bind() failed: " << strerror(errno) << std::endl;
            return -1;
        }

        return 0;
    }

    int m_sockfd;

private:
    ASocket(const ASocket&);
    ASocket& operator=(const ASocket&);
};

/* ==================== UDPSocket ==================== */

class UDPSocket : public ASocket
{
public:
    UDPSocket() : ASocket(SOCK_DGRAM)
    {
        // int bufsize = 65536;
        // setsockopt(m_sockfd, SOL_SOCKET, SO_SNDBUF, &bufsize, sizeof(bufsize));
        // setsockopt(m_sockfd, SOL_SOCKET, SO_RCVBUF, &bufsize, sizeof(bufsize));

    }

    int Send(const struct sockaddr_in* toAddr, const char* buffer, size_t length)
    {
        ssize_t sent = sendto(m_sockfd, buffer, length, 0,
                              reinterpret_cast<const struct sockaddr*>(toAddr),
                              sizeof(*toAddr));
        if (-1 == sent)
        {
            std::cerr << "sendto() failed: " << strerror(errno) << std::endl;
            return -1;
        }

        return 0;
    }

    ssize_t Receive(struct sockaddr_in* fromAddr, char* buffer, size_t bufSize)
    {
        socklen_t fromLen = sizeof(*fromAddr);

        ssize_t received = recvfrom(m_sockfd, buffer, bufSize - 1, 0,
                                    reinterpret_cast<struct sockaddr*>(fromAddr),
                                    &fromLen);
        if (-1 == received)
        {
            std::cerr << "recvfrom() failed: " << strerror(errno) << std::endl;
            return -1;
        }

        buffer[received] = '\0';
        return received;
    }

    

    static void MakeAddress(struct sockaddr_in* addr, const char* ip, uint16_t port)
    {
        memset(addr, 0, sizeof(*addr));
        addr->sin_family = AF_INET;
        addr->sin_port = htons(port);
        inet_pton(AF_INET, ip, &addr->sin_addr);
    }

    static void AddressToString(const struct sockaddr_in* addr, char* ipOut)
    {
        inet_ntop(AF_INET, &(addr->sin_addr), ipOut, INET_ADDRSTRLEN);
    }
};

/* ==================== UDPServerSocket ==================== */

class UDPServerSocket : public UDPSocket
{
public:
    explicit UDPServerSocket(uint16_t port)
    {
        Bind(port);
    }
};

/* ==================== UDPClientSocket ==================== */

class UDPClientSocket : public UDPSocket
{
public:
    UDPClientSocket(const char* serverIp, uint16_t port)
    {
        MakeAddress(&m_serverAddr, serverIp, port);
    }

    int Send(const char* buffer, size_t length)
    {
        return UDPSocket::Send(&m_serverAddr, buffer, length);
    }

    int EnableBroadcast()
    {
        int optval = 1;
        if (-1 == setsockopt(m_sockfd, SOL_SOCKET, SO_BROADCAST, &optval, sizeof(optval)))
        {
            std::cerr << "SO_BROADCAST failed: " << strerror(errno) << std::endl;
            return -1;
        }

        return 0;
    }
    
    int SendBroadcast(uint16_t port, const char* buffer, size_t length)
    {

        struct sockaddr_in broadcastAddr;
        memset(&broadcastAddr, 0, sizeof(broadcastAddr));
        broadcastAddr.sin_family = AF_INET;
        broadcastAddr.sin_port = htons(port);
        broadcastAddr.sin_addr.s_addr = htonl(INADDR_BROADCAST);

        return UDPSocket::Send(&broadcastAddr, buffer, length);
    }

private:
    struct sockaddr_in m_serverAddr;
};

} /* namespace ilrd */

#endif /* ILRD_RD175_SOCKET_HPP */
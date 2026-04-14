#include <cstdio>

#include <cstdlib> /* size_t */
#include <cstring> /* strcpy */
#include <cassert> /*  assert  */
#include <iostream>
#include <sys/socket.h>   /* socket, bind, sendto, recvfrom */
#include <netinet/in.h>   /* sockaddr_in, INADDR_ANY */
#include <arpa/inet.h>    /* inet_pton, inet_ntop, htons */
#include <unistd.h>       /* close */
#include <cerrno>

// #include "TCPPingPong.hpp"


int main()
{
    struct sockaddr_in sock_addr;
    memset(&sock_addr, 0, sizeof(sock_addr));
    sock_addr.sin_family = AF_INET;
    sock_addr.sin_port = htons(8080);
    sock_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    int m_sockfd;

    if (-1 == (m_sockfd = socket(AF_INET, SOCK_STREAM, 0)))
    {
        std::cout << "SOCKET FAILED: " << strerror(errno) << std::endl;
        return 1;
    }

    int optval = 1;
    if (-1 == setsockopt(m_sockfd, SOL_SOCKET, SO_REUSEADDR, &optval, sizeof(optval)))
    {
        std::cout << "SETSOCKOPT FAILED: " << strerror(errno) << std::endl;
        close(m_sockfd);
        return 1;
    }

    if (-1 == bind(m_sockfd, reinterpret_cast<struct sockaddr*>(&sock_addr), sizeof(sock_addr)))
    {
        std::cout << "BIND FAILED: " << strerror(errno) << std::endl;
        close(m_sockfd);
        return 1;
    }

    if (-1 == listen(m_sockfd, SOMAXCONN))
    {
        std::cout << "LISTEN FAILED: " << strerror(errno) << std::endl;
        close(m_sockfd);
        return 1;
    }
    struct sockaddr_in clientAddr;
    socklen_t clientLen = sizeof(clientAddr);

    std::cout << "Waiting for connections..." << std::endl;

    int clientFd = accept(m_sockfd, reinterpret_cast<struct sockaddr*>(&clientAddr), &clientLen);

    if (-1 == clientFd)
    {
        std::cout << "ACCEPT FAILED: " << strerror(errno) << std::endl;
        close(m_sockfd);
        return 1;
    }

    std::cout << "Client connected!" << std::endl;

    // Use clientFd for send()/recv() with this client
    char buffer[1024];
    ssize_t bytesReceived = recv(clientFd, buffer, sizeof(buffer) - 1, 0);

    if (bytesReceived > 0)
    {
        buffer[bytesReceived] = '\0';
        std::cout << "Received: " << buffer << std::endl;
        
        const char* response = "pong";
        send(clientFd, response, strlen(response), 0);
    }

    close(clientFd);
    close(m_sockfd);
    return 0;
}


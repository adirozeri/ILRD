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
    struct sockaddr_in serverAddr;
    memset(&serverAddr, 0, sizeof(serverAddr));
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(8080);

    int m_sockfd;

    if (-1 == (m_sockfd = socket(AF_INET, SOCK_STREAM, 0)))
    {
        std::cout << "SOCKET FAILED: " << strerror(errno) << std::endl;
        return 1;
    }

    if (1 != inet_pton(AF_INET, "192.168.1.156", &serverAddr.sin_addr))
    {
        std::cout << "INET_PTON FAILED: " << strerror(errno) << std::endl;
        close(m_sockfd);
        return 1;
    }

    if (-1 == connect(m_sockfd, reinterpret_cast<struct sockaddr*>(&serverAddr), sizeof(serverAddr)))
    {
        std::cout << "CONNECT FAILED: " << strerror(errno) << std::endl;
        close(m_sockfd);
        return 1;
    }
    else
    {
        std::cout << "Connection established" << std::endl;
    }
    const char* message = "ping";
    send(m_sockfd, message, strlen(message), 0);

    char buffer[1024];
    ssize_t bytesReceived = recv(m_sockfd, buffer, sizeof(buffer) - 1, 0);

    if (bytesReceived > 0)
    {
        buffer[bytesReceived] = '\0';
        std::cout << "Server response: " << buffer << std::endl;
    }

    close(m_sockfd);
    
}

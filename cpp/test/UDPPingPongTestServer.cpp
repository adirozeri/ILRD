#include "UDPPingPong.hpp"

int main()
{
    ilrd::UDPServerSocket server(8080);

    struct sockaddr_in fromAddr;
    char buffer[1024];
    char ip[INET_ADDRSTRLEN];

    while (true)
    {
        server.Receive(&fromAddr, buffer, sizeof(buffer));
        ilrd::UDPSocket::AddressToString(&fromAddr, ip);
        std::cout << "Received from " << ip << ": " << buffer << std::endl;

        server.Send(&fromAddr, "Pong", 4);
    }

    return 0;
}




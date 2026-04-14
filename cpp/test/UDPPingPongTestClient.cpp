#include "UDPPingPong.hpp"

int SendBroadcast();
int Send();

int main()
{
    // Send();
    SendBroadcast();
}
int Send()
{
    
    ilrd::UDPClientSocket client("192.168.1.156", 8080);

    client.Send("ping", 5);

    struct sockaddr_in fromAddr;
    char buffer[1024];
    client.Receive(&fromAddr, buffer, sizeof(buffer));
    char ip[INET_ADDRSTRLEN];
    ilrd::UDPSocket::AddressToString(&fromAddr, ip);
    std::cout << "Reply from " << ip << ": " << buffer << std::endl;

    return 0;
}


int SendBroadcast()
{
    ilrd::UDPClientSocket client("0.0.0.0", 0);
    client.EnableBroadcast();
    client.SendBroadcast(8080, "ping", 13);

    struct sockaddr_in fromAddr;
    char buffer[1024];
    client.Receive(&fromAddr, buffer, sizeof(buffer));

    char ip[INET_ADDRSTRLEN];
    ilrd::UDPSocket::AddressToString(&fromAddr, ip);
    std::cout << "Reply from " << ip << ": " << buffer << std::endl;


    return 0;
}
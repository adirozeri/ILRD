/* master.cpp */
/* compile: g++ -std=c++17 -I/home/adir/git/cpp/project/Utils/include master.cpp -o master */

#include <iostream>
#include "UDP.hpp"

using namespace ilrd;

int main()
{
    UDPServerSocket recv_socket(5000);
    UDPClientSocket send_socket("127.0.0.1", 5001);

    std::cout << "Master ready:" << std::endl;

    std::string line;
    while (std::getline(std::cin, line))
    {
        send_socket.Send(line.c_str(), line.size());

        char buffer[1024];
        struct sockaddr_in from;
        ssize_t n = recv_socket.Receive(&from, buffer, sizeof(buffer));
        if (0 < n)
        {
            std::cout << "[minion]: " << buffer << std::endl;
        }
    }

    return 0;
}
/* minion.cpp */
/* compile: g++ -std=c++17 -I/home/adir/git/cpp/project/Utils/include minion.cpp -o minion */

#include <iostream>
#include "UDP.hpp"

using namespace ilrd;

int main()
{
    UDPServerSocket recv_socket(5001);
    UDPClientSocket send_socket("127.0.0.1", 5000);

    std::cout << "Minion ready:" << std::endl;

    std::string line;
    while (std::getline(std::cin, line))
    {
        send_socket.Send(line.c_str(), line.size());

        char buffer[1024];
        struct sockaddr_in from;
        ssize_t n = recv_socket.Receive(&from, buffer, sizeof(buffer));
        if (0 < n)
        {
            std::cout << "[master]: " << buffer << std::endl;
        }
    }

    return 0;
}
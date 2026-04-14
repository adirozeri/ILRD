#include <memory>

#include "Messages.hpp"
#include "MinionProxy.hpp"
#include "UID.hpp"
#include "UDP.hpp"

namespace ilrd
{

//╔══════════════════════════════════════════════════════════════════════════════════╗
//║                                      MinionProxy                                 ║
//╚══════════════════════════════════════════════════════════════════════════════════╝


MinionProxy::MinionProxy(const char* minion_ip, uint16_t minion_port)
    : m_send_socket(minion_ip, minion_port)//,      m_recv_socket(response_port)
{
    Singleton<Logger>::GetInstance()->Log(Message::INFO, "[MinionProxy::MinionProxy]: created with minion IP " + std::string(minion_ip) + ", minion port " + std::to_string(minion_port) /* + " and response port " + std::to_string(response_port) */);
}


void MinionProxy::Read(size_t offset, size_t length, const UID& uid)
{
    std::shared_ptr<AMessageHeader> read_msg = std::make_shared<ReadMessage>(offset, length, uid);
    size_t msg_size = read_msg->GetSize() + sizeof(size_t);
    char* buffer = new char[msg_size];
    
    read_msg->ToBuffer(buffer);
    Singleton<Logger>::GetInstance()->Log(Message::INFO, "[MinionProxy::Read]: Prepared ReadMessage with buffer size " + std::to_string(read_msg->GetSize()) + " bytes");

    m_send_socket.Send(buffer, msg_size);
    Singleton<Logger>::GetInstance()->Log(Message::INFO, "[MinionProxy::Read]: Sent read request to minion with UID " + std::to_string(uid.GetUID()) + ", offset " + std::to_string(offset) + ", length " + std::to_string(length));
    delete[] buffer;
}

void MinionProxy::Write(size_t offset, size_t length, const char* write_data, const UID& uid)
{
    
    std::shared_ptr<AMessageHeader> write_msg = std::make_shared<WriteMessage>(offset, length, uid, write_data);
    size_t msg_size = write_msg->GetSize() + sizeof(size_t);
    char* buffer = new char[msg_size];

    write_msg->ToBuffer(buffer);
    Singleton<Logger>::GetInstance()->Log(Message::INFO, "[MinionProxy::Write]: Prepared WriteMessage with buffer size " + std::to_string(write_msg->GetSize()) + " bytes");

    m_send_socket.Send(buffer, msg_size);  
    Singleton<Logger>::GetInstance()->Log(Message::INFO, "[MinionProxy::Write]: Sent write request to minion with UID " + std::to_string(uid.GetUID()) + ", offset " + std::to_string(offset) + ", length " + std::to_string(length));
    delete[] buffer;
    
}

 


} // namespace ilrd
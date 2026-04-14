#ifndef ILRD_RD175_IMESSAGEHEADER_HPP
#define ILRD_RD175_IMESSAGEHEADER_HPP

#include <cstddef>
#include "UID.hpp"
// #include "Singleton.hpp"
#include "Logger.hpp"
namespace ilrd
{

enum MESSAGE_TYPE
{
    READ = 0,
    WRITE = 1,
    READ_RESPONSE = 2,
    WRITE_RESPONSE = 3,
    MESSAGE_TYPE_SIZE
};

class AMessageHeader
{
public:
    inline AMessageHeader() : m_uid(UID()), m_message_type(READ) {}

    inline AMessageHeader(UID uid, MESSAGE_TYPE type);
    virtual char* ToBuffer(char* p_buffer) = 0;
    virtual char* FromBuffer(char* p_buffer) = 0;
    virtual size_t GetSize() const = 0;
    virtual ~AMessageHeader() = default;

    inline size_t GetUID() const;
    inline size_t GetMessageHeaderSize() const;

protected:
    inline char* BaseToBuffer(char* p_buffer);
    inline char* BaseFromBuffer(char* p_buffer);

private:
    MESSAGE_TYPE m_message_type;
    UID m_uid;
};

inline AMessageHeader::AMessageHeader(UID uid, MESSAGE_TYPE type)
    : m_uid(uid), m_message_type(type)
{}

inline size_t AMessageHeader::GetUID() const
{
    return m_uid.GetUID();
}

inline size_t AMessageHeader::GetMessageHeaderSize() const
{
    // Singleton<Logger>::GetInstance()->Log(Message::INFO, "[AMessageHeader::GetMessageHeaderSize]: UID " + std::to_string(m_uid.GetUID()) + ": Calculating message header size: size of MESSAGE_TYPE (" + std::to_string(sizeof(MESSAGE_TYPE)) + " bytes) + size of UID (" + std::to_string(m_uid.GetSize()) + " bytes) = " + std::to_string(sizeof(MESSAGE_TYPE) + m_uid.GetSize()) + " bytes");    
    return sizeof(MESSAGE_TYPE) + m_uid.GetSize();
}

inline char* AMessageHeader::BaseToBuffer(char* p_buffer)
{
    *reinterpret_cast<MESSAGE_TYPE*>(p_buffer) = m_message_type;
    /* test: read it back */
    MESSAGE_TYPE object_type = *reinterpret_cast<MESSAGE_TYPE*>(p_buffer);
    // Singleton<Logger>::GetInstance()->Log(Message::INFO, "[AMessageHeader::BaseToBuffer] verify object_type = " + std::to_string(object_type));

    
    p_buffer += sizeof(MESSAGE_TYPE);

    p_buffer = m_uid.ToBuffer(p_buffer);
    // Singleton<Logger>::GetInstance()->Log(Message::INFO, "[AMessageHeader::BaseToBuffer]: Serialized AMessageHeader with UID " +  std::to_string(m_uid.GetUID()) + " and message type " + std::to_string(m_message_type) + " to buffer");
    return p_buffer;
}

inline char* AMessageHeader::BaseFromBuffer(char* p_buffer)
{
    m_message_type = *reinterpret_cast<MESSAGE_TYPE*>(p_buffer);
    p_buffer += sizeof(MESSAGE_TYPE);

    p_buffer = m_uid.FromBuffer(p_buffer);
    // Singleton<Logger>::GetInstance()->Log(Message::INFO, "[AMessageHeader::BaseFromBuffer]: Deserialized AMessageHeader with UID " + std::to_string(m_uid.GetUID()) + " and message type " + std::to_string(m_message_type) + " from buffer");
    return p_buffer;
}

} /* namespace ilrd */

#endif /* ILRD_RD175_IMESSAGEHEADER_HPP */
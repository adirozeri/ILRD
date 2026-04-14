
#ifndef ILRD_RD175_MESSAGES_HPP
#define ILRD_RD175_MESSAGES_HPP

#include <cstring>
#include <memory>
#include <vector>
#include "AMessageHeader.hpp"
#include "UID.hpp"
#include "Logger.hpp"

namespace ilrd
{

class ReadMessage : public AMessageHeader
{
public:
    inline ReadMessage();
    inline ReadMessage(size_t offset, size_t length, UID uid);
    inline char* ToBuffer(char* p_buffer);
    inline char* FromBuffer(char* p_buffer);
    inline size_t GetSize() const;
    inline size_t GetOffset() const;
    inline size_t GetLength() const;

private:
    size_t m_offset;
    size_t m_length;
};

class WriteMessage : public AMessageHeader
{
public:
    inline WriteMessage();
    inline WriteMessage(size_t offset, size_t length, UID uid, const char* write_data);
    inline char* ToBuffer(char* p_buffer);
    inline char* FromBuffer(char* p_buffer);
    inline size_t GetSize() const;
    inline size_t GetOffset() const;
    inline size_t GetLength() const;
    inline const char* GetData() const;

private:
    size_t m_offset;
    size_t m_length;
    const char* m_write_data;
    std::unique_ptr<char[]> m_owned_data;
};

class ReadResponseMessage : public AMessageHeader
{
public:
    inline ReadResponseMessage();
    inline ReadResponseMessage(UID uid, const char* read_data, size_t length, bool success);
    inline char* ToBuffer(char* p_buffer);
    inline char* FromBuffer(char* p_buffer);
    inline size_t GetSize() const;
    inline const char* GetData() const;
    inline size_t GetLength() const;
    inline bool IsSuccess() const;

private:
    std::vector<char> m_data_buf;
    const char* m_read_data;
    size_t m_length;
    bool m_success;
};

class WriteResponseMessage : public AMessageHeader
{
public:
    inline WriteResponseMessage();
    inline WriteResponseMessage(UID uid, bool success);
    inline char* ToBuffer(char* p_buffer);
    inline char* FromBuffer(char* p_buffer);
    inline size_t GetSize() const;
    inline bool IsSuccess() const;

private:
    bool m_success;
};

/*
 * ReadMessage
 */
inline ReadMessage::ReadMessage()
    : AMessageHeader(UID(), MESSAGE_TYPE::READ),
      m_offset(0),
      m_length(0)
{}

inline ReadMessage::ReadMessage(size_t offset, size_t length, UID uid)
    : AMessageHeader(uid, MESSAGE_TYPE::READ),
      m_offset(offset),
      m_length(length)
{}

inline char* ReadMessage::ToBuffer(char* p_buffer)
{
    *reinterpret_cast<size_t*>(p_buffer) = GetSize();
    p_buffer += sizeof(size_t);
    p_buffer = BaseToBuffer(p_buffer);

    *reinterpret_cast<size_t*>(p_buffer) = m_offset;
    p_buffer += sizeof(size_t);

    *reinterpret_cast<size_t*>(p_buffer) = m_length;
    p_buffer += sizeof(size_t);

    return p_buffer;
}

inline char* ReadMessage::FromBuffer(char* p_buffer)
{
    /* skip size prefix */
    p_buffer += sizeof(size_t);
    p_buffer = BaseFromBuffer(p_buffer);

    m_offset = *reinterpret_cast<size_t*>(p_buffer);
    p_buffer += sizeof(size_t);

    m_length = *reinterpret_cast<size_t*>(p_buffer);
    p_buffer += sizeof(size_t);

    return p_buffer;
}

inline size_t ReadMessage::GetSize() const
{
    return GetMessageHeaderSize() + sizeof(size_t) + sizeof(size_t);
}

inline size_t ReadMessage::GetOffset() const { return m_offset; }
inline size_t ReadMessage::GetLength() const { return m_length; }

/*
 * WriteMessage
 */
inline WriteMessage::WriteMessage()
    : AMessageHeader(UID(), MESSAGE_TYPE::WRITE),
      m_offset(0),
      m_length(0),
      m_write_data(nullptr),
      m_owned_data()
{}

inline WriteMessage::WriteMessage(size_t offset, size_t length, UID uid, const char* write_data)
    : AMessageHeader(uid, MESSAGE_TYPE::WRITE),
      m_offset(offset),
      m_length(length),
      m_write_data(write_data),
      m_owned_data()
{}

inline char* WriteMessage::ToBuffer(char* p_buffer)
{
    *reinterpret_cast<size_t*>(p_buffer) = GetSize();
    p_buffer += sizeof(size_t);
    p_buffer = BaseToBuffer(p_buffer);

    *reinterpret_cast<size_t*>(p_buffer) = m_offset;
    p_buffer += sizeof(size_t);

    *reinterpret_cast<size_t*>(p_buffer) = m_length;
    p_buffer += sizeof(size_t);

    memcpy(p_buffer, m_write_data, m_length);
    p_buffer += m_length;

    return p_buffer;
}

inline char* WriteMessage::FromBuffer(char* p_buffer)
{
    /* skip size prefix */
    p_buffer += sizeof(size_t);
    p_buffer = BaseFromBuffer(p_buffer);

    m_offset = *reinterpret_cast<size_t*>(p_buffer);
    p_buffer += sizeof(size_t);

    m_length = *reinterpret_cast<size_t*>(p_buffer);
    p_buffer += sizeof(size_t);

    m_owned_data.reset(new char[m_length]);
    memcpy(m_owned_data.get(), p_buffer, m_length);
    m_write_data = m_owned_data.get();
    p_buffer += m_length;

    return p_buffer;
}

inline size_t WriteMessage::GetSize() const
{
    return GetMessageHeaderSize() + sizeof(size_t) + sizeof(size_t) + m_length;
}

inline size_t WriteMessage::GetOffset() const      { return m_offset; }
inline size_t WriteMessage::GetLength() const      { return m_length; }
inline const char* WriteMessage::GetData() const   { return m_write_data; }

/*
 * ReadResponseMessage
 */
inline ReadResponseMessage::ReadResponseMessage()
    : AMessageHeader(UID(), MESSAGE_TYPE::READ_RESPONSE),
      m_data_buf(),
      m_read_data(nullptr),
      m_length(0),
      m_success(false)
{}

inline ReadResponseMessage::ReadResponseMessage(UID uid, const char* read_data, size_t length, bool success)
    : AMessageHeader(uid, MESSAGE_TYPE::READ_RESPONSE),
      m_data_buf(),
      m_read_data(read_data),
      m_length(length),
      m_success(success)
{}

inline char* ReadResponseMessage::ToBuffer(char* p_buffer)
{
    *reinterpret_cast<size_t*>(p_buffer) = GetSize();
    p_buffer += sizeof(size_t);
    p_buffer = BaseToBuffer(p_buffer);

    *reinterpret_cast<size_t*>(p_buffer) = m_length;
    p_buffer += sizeof(size_t);

    *reinterpret_cast<bool*>(p_buffer) = m_success;
    p_buffer += sizeof(bool);

    memcpy(p_buffer, m_read_data, m_length);
    p_buffer += m_length;

    return p_buffer;
}

inline char* ReadResponseMessage::FromBuffer(char* p_buffer)
{
    /* skip size prefix */
    p_buffer += sizeof(size_t);
    p_buffer = BaseFromBuffer(p_buffer);

    m_length = *reinterpret_cast<size_t*>(p_buffer);
    p_buffer += sizeof(size_t);

    m_success = *reinterpret_cast<bool*>(p_buffer);
    p_buffer += sizeof(bool);

    m_data_buf.assign(p_buffer, p_buffer + m_length);
    m_read_data = m_data_buf.data();
    p_buffer += m_length;

    return p_buffer;
}

inline size_t ReadResponseMessage::GetSize() const
{
    return GetMessageHeaderSize() + sizeof(size_t) + sizeof(bool) + m_length;
}

inline const char* ReadResponseMessage::GetData() const { return m_read_data; }
inline size_t ReadResponseMessage::GetLength() const    { return m_length; }
inline bool ReadResponseMessage::IsSuccess() const      { return m_success; }

/*
 * WriteResponseMessage
 */
inline WriteResponseMessage::WriteResponseMessage()
    : AMessageHeader(UID(), MESSAGE_TYPE::WRITE_RESPONSE),
      m_success(false)
{}

inline WriteResponseMessage::WriteResponseMessage(UID uid, bool success)
    : AMessageHeader(uid, MESSAGE_TYPE::WRITE_RESPONSE),
      m_success(success)
{}

inline char* WriteResponseMessage::ToBuffer(char* p_buffer)
{
    *reinterpret_cast<size_t*>(p_buffer) = GetSize();
    p_buffer += sizeof(size_t);
    p_buffer = BaseToBuffer(p_buffer);

    *reinterpret_cast<bool*>(p_buffer) = m_success;
    p_buffer += sizeof(bool);

    return p_buffer;
}

inline char* WriteResponseMessage::FromBuffer(char* p_buffer)
{
    /* skip size prefix */
    p_buffer += sizeof(size_t);
    p_buffer = BaseFromBuffer(p_buffer);

    m_success = *reinterpret_cast<bool*>(p_buffer);
    p_buffer += sizeof(bool);

    return p_buffer;
}

inline size_t WriteResponseMessage::GetSize() const
{
    return GetMessageHeaderSize() + sizeof(bool);
}

inline bool WriteResponseMessage::IsSuccess() const { return m_success; }

} /* namespace ilrd */

#endif /* ILRD_RD175_MESSAGES_HPP */


// #ifndef ILRD_RD175_MESSAGES_HPP
// #define ILRD_RD175_MESSAGES_HPP

// #include <cstring>
// #include "AMessageHeader.hpp"
// #include "UID.hpp"
// // #include "Singleton.hpp"
// #include "Logger.hpp"
// namespace ilrd
// {

// class ReadMessage : public AMessageHeader
// {
// public:
//     inline ReadMessage() : AMessageHeader(UID(), MESSAGE_TYPE::READ), m_offset(0), m_length(0) {}

//     inline ReadMessage(size_t offset, size_t length, UID uid);
//     inline char* ToBuffer(char* p_buffer);
//     inline char* FromBuffer(char* p_buffer);
//     inline size_t GetSize() const;
//     inline size_t GetOffset() const;
//     inline size_t GetLength() const;

// private:
//     size_t m_offset;
//     size_t m_length;
// };

// class WriteMessage : public AMessageHeader
// {
// public:
//     inline WriteMessage() : AMessageHeader(UID(), MESSAGE_TYPE::WRITE), m_offset(0), m_length(0), m_data(nullptr) {}

//     inline WriteMessage(size_t offset, size_t length, UID uid, const char* write_data);
//     inline char* ToBuffer(char* p_buffer);
//     inline char* FromBuffer(char* p_buffer);
//     inline size_t GetSize() const;
//     inline size_t GetOffset() const;
//     inline size_t GetLength() const;
//     inline char* GetData() const;

// private:
//     size_t m_offset;
//     size_t m_length;
//     std::unique_ptr<char[]> m_data;
// };

// class ReadResponseMessage : public AMessageHeader
// {
// public:
//     inline ReadResponseMessage(UID uid, const char* read_data, size_t length, bool success);
//     inline ReadResponseMessage();
//     inline char* ToBuffer(char* p_buffer);
//     inline char* FromBuffer(char* p_buffer);
//     inline size_t GetSize() const;
//     inline const char* GetData() const;
//     inline size_t GetLength() const;
//     inline bool IsSuccess() const;

// private:
//     std::vector<char> m_data_buf;
//     const char* m_read_data;
//     size_t m_length;
//     bool m_success;
// };
// class WriteResponseMessage : public AMessageHeader
// {
// public:
//     inline WriteResponseMessage();
//     inline WriteResponseMessage(UID uid, bool success);
//     inline char* ToBuffer(char* p_buffer);
//     inline char* FromBuffer(char* p_buffer);
//     inline size_t GetSize() const;
//     inline bool IsSuccess() const;

// private:
//     bool m_success;
// };

// /*
//  * ReadMessage
//  */
// inline ReadMessage::ReadMessage(size_t offset, size_t length, UID uid)
//     : AMessageHeader(uid, MESSAGE_TYPE::READ),
//       m_offset(offset),
//       m_length(length)
// {
//     // Singleton<Logger>::GetInstance()->Log(Message::INFO, "[ReadMessage::ReadMessage] created with UID " + std::to_string(uid.GetUID()) + ", offset " + std::to_string(offset) + ", length " + std::to_string(length));
// }

// inline char* ReadMessage::ToBuffer(char* p_buffer)
// {
//     *reinterpret_cast<size_t*>(p_buffer) = GetSize()/*  - sizeof(size_t) */;
//     p_buffer += sizeof(size_t);
//     // Singleton<Logger>::GetInstance()->Log(Message::INFO, "[ReadMessage::ToBuffer] Writing size prefix: " + std::to_string(GetSize()) + " bytes to buffer");
//     p_buffer = BaseToBuffer(p_buffer);

//     *reinterpret_cast<size_t*>(p_buffer) = m_offset;
//     p_buffer += sizeof(size_t);

//     *reinterpret_cast<size_t*>(p_buffer) = m_length;
//     p_buffer += sizeof(size_t);
//     // Singleton<Logger>::GetInstance()->Log(Message::INFO, "[ReadMessage::ToBuffer] Serialized ReadMessage with Size " + std::to_string(GetSize()) +" UID " + std::to_string(GetUID()) + ", offset " + std::to_string(m_offset) + ", length " + std::to_string(m_length) + " to buffer");
//     return p_buffer;
// }


// inline char* ReadMessage::FromBuffer(char* p_buffer)
// {
//     /* skip size prefix */
//     p_buffer += sizeof(size_t);

//     p_buffer = BaseFromBuffer(p_buffer);

//     m_offset = *reinterpret_cast<size_t*>(p_buffer);
//     p_buffer += sizeof(size_t);

//     m_length = *reinterpret_cast<size_t*>(p_buffer);
//     p_buffer += sizeof(size_t);

//     return p_buffer;
// }

// inline size_t ReadMessage::GetSize() const
// {
//     return GetMessageHeaderSize() + sizeof(size_t) + sizeof(size_t);
// }

// inline size_t ReadMessage::GetOffset() const { return m_offset; }
// inline size_t ReadMessage::GetLength() const { return m_length; }

// /*
//  * WriteMessage
//  */
// inline WriteMessage::WriteMessage(size_t offset, size_t length, UID uid, const char* write_data)
//     : AMessageHeader(uid, MESSAGE_TYPE::WRITE),
//       m_offset(offset),
//       m_length(length),
//       m_write_data()
// {}

// inline char* WriteMessage::ToBuffer(char* p_buffer)
// {
//     *reinterpret_cast<size_t*>(p_buffer) = GetSize()/*  - sizeof(size_t) */;
//     p_buffer = BaseToBuffer(p_buffer);

//     *reinterpret_cast<size_t*>(p_buffer) = m_offset;
//     p_buffer += sizeof(size_t);

//     *reinterpret_cast<size_t*>(p_buffer) = m_length;
//     p_buffer += sizeof(size_t);

//     memcpy(p_buffer, m_write_data, m_length);
//     p_buffer += m_length;

//     return p_buffer;
// }

// inline char* WriteMessage::FromBuffer(char* p_buffer)
// {
//     /* skip size prefix */
//     p_buffer += sizeof(size_t);
//     p_buffer = BaseFromBuffer(p_buffer);

//     m_offset = *reinterpret_cast<size_t*>(p_buffer);
//     p_buffer += sizeof(size_t);

//     m_length = *reinterpret_cast<size_t*>(p_buffer);
//     p_buffer += sizeof(size_t);

//     m_write_data = p_buffer;
//     memcpy(m_write_data, p_buffer, m_length);

//     p_buffer += m_length;

//     return p_buffer;
// }

// inline size_t WriteMessage::GetSize() const
// {
//     return GetMessageHeaderSize() + sizeof(size_t) + sizeof(size_t) + m_length;
// }

// inline size_t WriteMessage::GetOffset() const  { return m_offset; }
// inline size_t WriteMessage::GetLength() const  { return m_length; }
// inline char* WriteMessage::GetData() const { return m_write_data; }

// /*
//  * ReadResponseMessage
//  */
// inline ReadResponseMessage::ReadResponseMessage(UID uid, const char* read_data, size_t length, bool success)
//     : AMessageHeader(uid, MESSAGE_TYPE::READ_RESPONSE),
//       m_read_data(read_data),
//       m_length(length),
//       m_success(success)
// {}

// inline ReadResponseMessage::ReadResponseMessage()
//     : AMessageHeader(UID(), MESSAGE_TYPE::WRITE_RESPONSE),
//       m_read_data(nullptr),
//       m_length(0),
//       m_success(false)
// {}

// inline char* ReadResponseMessage::ToBuffer(char* p_buffer)
// {
//     *reinterpret_cast<size_t*>(p_buffer) = GetSize()/*  - sizeof(size_t) */;
//     p_buffer += sizeof(size_t);
//     // Singleton<Logger>::GetInstance()->Log(Message::INFO, "[ReadMessage::ToBuffer] Writing size prefix: " + std::to_string(GetSize()) + " bytes to buffer");
//     p_buffer = BaseToBuffer(p_buffer);
    

//     *reinterpret_cast<size_t*>(p_buffer) = m_length;
//     p_buffer += sizeof(size_t);

//     *reinterpret_cast<bool*>(p_buffer) = m_success;
//     p_buffer += sizeof(bool);

//     memcpy(p_buffer, m_read_data, m_length);
//     p_buffer += m_length;

//     return p_buffer;
// }

// inline char* ReadResponseMessage::FromBuffer(char* p_buffer)
// {
//     p_buffer += sizeof(size_t);
//     p_buffer = BaseFromBuffer(p_buffer);

//     m_length = *reinterpret_cast<size_t*>(p_buffer);
//     p_buffer += sizeof(size_t);

//     m_success = *reinterpret_cast<bool*>(p_buffer);
//     p_buffer += sizeof(bool);

//     m_data_buf.assign(p_buffer, p_buffer + m_length);
//     m_read_data = m_data_buf.data();
//     p_buffer += m_length;

//     return p_buffer;
// }
// inline size_t ReadResponseMessage::GetSize() const
// {
//     return GetMessageHeaderSize() + sizeof(size_t) + sizeof(bool) + m_length;
// }

// inline const char* ReadResponseMessage::GetData() const { return m_read_data; }
// inline size_t ReadResponseMessage::GetLength() const    { return m_length; }
// inline bool ReadResponseMessage::IsSuccess() const      { return m_success; }

// /*
//  * WriteResponseMessage
//  */
// inline WriteResponseMessage::WriteResponseMessage(UID uid, bool success)
//     : AMessageHeader(uid, MESSAGE_TYPE::WRITE_RESPONSE),
//       m_success(success)
// {}
// inline WriteResponseMessage::WriteResponseMessage()
//     : AMessageHeader(UID(), MESSAGE_TYPE::WRITE_RESPONSE),
//       m_success(false)
// {}

// inline char* WriteResponseMessage::ToBuffer(char* p_buffer)
// {
//     p_buffer = BaseToBuffer(p_buffer);

//     *reinterpret_cast<bool*>(p_buffer) = m_success;
//     p_buffer += sizeof(bool);

//     return p_buffer;
// }

// inline char* WriteResponseMessage::FromBuffer(char* p_buffer)
// {
//     p_buffer = BaseFromBuffer(p_buffer);

//     m_success = *reinterpret_cast<bool*>(p_buffer);
//     p_buffer += sizeof(bool);

//     return p_buffer;
// }

// inline size_t WriteResponseMessage::GetSize() const
// {
//     return GetMessageHeaderSize() + sizeof(bool);
// }

// inline bool WriteResponseMessage::IsSuccess() const { return m_success; }

// } /* namespace ilrd */

// #endif /* ILRD_RD175_MESSAGES_HPP */
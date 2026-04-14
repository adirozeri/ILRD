#ifndef ILRD_RD175_MASTERARGS_HPP
#define ILRD_RD175_MASTERARGS_HPP

#include <memory>
#include <string>

#include "InputProxy.hpp"
#include "UID.hpp"
#include "Singleton.hpp"
#include "Logger.hpp"
namespace ilrd
{

enum KeyTypes { READ_ARGS, WRITE_ARGS, READ_RESPONSE_ARGS, WRITE_RESPONSE_ARGS };

class ReadArgs : public IKeyArgs
{
public:
	// ReadArgs(IKeyArgs);

	ReadArgs(size_t offset,size_t length, uint64_t nbd_request_id);
	virtual int GetKey();
    
    inline size_t GetOffset() const;
    inline size_t GetLength() const;
    inline uint64_t GetNBDRequestId() const;
    
    inline void SetOffset(size_t offset);
    inline void SetLength(size_t length);
    inline void SetNBDRequestId(uint64_t nbd_request_id);
	
private:
	int m_offset;
	int m_length;
	uint64_t m_nbd_request_id;
};

class WriteArgs : public IKeyArgs
{
public:
    WriteArgs(size_t offset, size_t length, uint64_t nbd_request_id, char* buffer);
    virtual int GetKey();

    inline size_t GetOffset() const;
    inline size_t GetLength() const;
    inline uint64_t GetNBDRequestId() const;
    inline const char* GetBuffer() const;

    inline void SetOffset(size_t offset);
    inline void SetLength(size_t length);
    inline void SetNBDRequestId(uint64_t nbd_request_id);
    // inline void SetBuffer(std::shared_ptr<std::byte[]> buffer);

private:
    size_t m_offset;
    size_t m_length;
    uint64_t m_nbd_request_id;
    std::unique_ptr<char[]> m_data;
};

class ReadResponseArgs : public IKeyArgs
{
public:
    inline ReadResponseArgs(UID uid, bool success, const char* data, size_t length, uint64_t nbd_request_id)
        : m_uid(uid), m_success(success), m_length(length), m_nbd_request_id(nbd_request_id),
          m_data(new char[length])
    {
        memcpy(m_data.get(), data, length);
    }


    inline int GetKey() { return KeyTypes::READ_RESPONSE_ARGS; }
    inline UID GetUID() const { return m_uid; }
    inline bool IsSuccess() const { return m_success; }
    inline size_t GetLength() const { return m_length; }
    inline uint64_t GetNBDRequestId() const { return m_nbd_request_id; }
    inline const char* GetData() const { return m_data.get(); }

private:
    UID m_uid;
    bool m_success;
    size_t m_length;
    uint64_t m_nbd_request_id;
    std::unique_ptr<char[]> m_data;

};

class WriteResponseArgs : public IKeyArgs
{
public:
    inline WriteResponseArgs(UID uid, bool success, uint64_t nbd_request_id)
        : m_uid(uid), m_success(success), m_nbd_request_id(nbd_request_id)
    {}

    inline int GetKey() { return KeyTypes::WRITE_RESPONSE_ARGS; }
    inline UID GetUID() const { return m_uid; }
    inline bool IsSuccess() const { return m_success; }
    inline uint64_t GetNBDRequestId() const { return m_nbd_request_id; }

private:
    UID m_uid;
    bool m_success;
    uint64_t m_nbd_request_id;
};

//╔══════════════════════════════════════════════════════════════════════════════════╗
//║                                      ReadArgs                                    ║
//╚══════════════════════════════════════════════════════════════════════════════════╝
inline ReadArgs::ReadArgs( size_t offset, size_t length, size_t nbd_request_id)
    : m_offset (offset), m_length(length), m_nbd_request_id(nbd_request_id)
{
    Singleton<Logger>::GetInstance()->Log(Message::INFO, "[ReadArgs::ReadArgs] ReadArgs created with offset " + std::to_string(offset) + ", length " + std::to_string(length) + " and nbd_id " + std::to_string(nbd_request_id));
}

inline int ReadArgs::GetKey()
{
    return READ_ARGS;
}
inline size_t ReadArgs::GetOffset() const                   { return m_offset; }
inline size_t ReadArgs::GetLength() const                   { return m_length; }
inline size_t ReadArgs::GetNBDRequestId() const             { return m_nbd_request_id; }
inline void ReadArgs::SetOffset(size_t offset)              { m_offset = offset; }
inline void ReadArgs::SetLength(size_t length)              { m_length = length; }
inline void ReadArgs::SetNBDRequestId(size_t nbd_request_id){ m_nbd_request_id = m_nbd_request_id; }


//╔══════════════════════════════════════════════════════════════════════════════════╗
//║                                      WriteArgs                                    ║
//╚══════════════════════════════════════════════════════════════════════════════════╝
inline WriteArgs::WriteArgs(size_t offset, size_t length, uint64_t nbd_request_id, char* buffer)
    : m_offset (offset), m_length(length), m_nbd_request_id(nbd_request_id), m_data(new char[length])
{
    Singleton<Logger>::GetInstance()->Log(Message::INFO, "[WriteArgs::WriteArgs] WriteArgs created with offset " + std::to_string(offset) + ", length " + std::to_string(length) + ", nbd_id " + std::to_string(nbd_request_id) + " and buffer at address " + std::to_string(reinterpret_cast<size_t>(buffer)));
    memcpy(m_data.get(), buffer, length);
}

inline int WriteArgs::GetKey()                                        { return WRITE_ARGS; }
inline size_t WriteArgs::GetOffset() const                            { return m_offset; }
inline size_t WriteArgs::GetLength() const                            { return m_length; }
inline uint64_t WriteArgs::GetNBDRequestId() const                    { return m_nbd_request_id; }
inline const char* WriteArgs::GetBuffer() const      { return m_data.get(); }
inline void WriteArgs::SetOffset(size_t offset)                       { m_offset = offset; }
inline void WriteArgs::SetLength(size_t length)                       { m_length = length; }
inline void WriteArgs::SetNBDRequestId(uint64_t nbd_request_id)       { m_nbd_request_id = nbd_request_id; }
// inline void WriteArgs::SetBuffer(std::shared_ptr<std::byte[]> buffer) { m_buffer = buffer; }

} // namespace ilrd

#endif // ILRD_RD175_MASTERARGS_HPP
#ifndef ILRD_RD175_MINIONARGS_HPP
#define ILRD_RD175_MINIONARGS_HPP

#include <memory>
#include <cstddef>

#include "InputProxy.hpp"
#include "UID.hpp"

namespace ilrd
{

enum KeyTypes { READ_ARGS, WRITE_ARGS };

class MinionReadArgs : public IKeyArgs
{
public:
    inline MinionReadArgs(size_t offset, size_t length, UID uid);
    inline virtual int GetKey();

    inline size_t GetOffset() const;
    inline size_t GetLength() const;
    inline UID GetUID() const;

private:
    size_t m_offset;
    size_t m_length;
    UID m_uid;
};

class MinionWriteArgs : public IKeyArgs
{
public:
    inline MinionWriteArgs(size_t offset,
                           size_t length,
                           UID uid,
                           std::shared_ptr<std::byte[]> buffer);
    inline virtual int GetKey();

    inline size_t GetOffset() const;
    inline size_t GetLength() const;
    inline UID GetUID() const;
    inline std::shared_ptr<std::byte[]> GetBuffer() const;

private:
    size_t m_offset;
    size_t m_length;
    UID m_uid;
    std::shared_ptr<std::byte[]> m_buffer;
};

/*
 * MinionReadArgs
 */
inline MinionReadArgs::MinionReadArgs(size_t offset, size_t length, UID uid)
    : m_offset(offset), m_length(length), m_uid(uid)
{}

inline int MinionReadArgs::GetKey()        { return READ_ARGS; }
inline size_t MinionReadArgs::GetOffset() const { return m_offset; }
inline size_t MinionReadArgs::GetLength() const { return m_length; }
inline UID MinionReadArgs::GetUID() const       { return m_uid; }

/*
 * MinionWriteArgs
 */
inline MinionWriteArgs::MinionWriteArgs(size_t offset,
                                        size_t length,
                                        UID uid,
                                        std::shared_ptr<std::byte[]> buffer)
    : m_offset(offset), m_length(length), m_uid(uid), m_buffer(buffer)
{}

inline int MinionWriteArgs::GetKey()             { return WRITE_ARGS; }
inline size_t MinionWriteArgs::GetOffset() const { return m_offset; }
inline size_t MinionWriteArgs::GetLength() const { return m_length; }
inline UID MinionWriteArgs::GetUID() const       { return m_uid; }
inline std::shared_ptr<std::byte[]> MinionWriteArgs::GetBuffer() const { return m_buffer; }

} /* namespace ilrd */

#endif /* ILRD_RD175_MINIONARGS_HPP */
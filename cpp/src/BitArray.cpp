#include <iostream>

#include "BitArray.hpp"

namespace ilrd
{
// ==================== BitArray ====================
BitArray::BitArray(size_t bit_count): m_bit_array((bit_count + 7) / 8, 0)
{
}

BitArray::~BitArray() noexcept{}

BitArray::BitArray(const BitArray& other) : m_bit_array(other.m_bit_array)
{}

BitArray& BitArray::operator=(const BitArray& other)
{
    BitArray temp = BitArray(other);
    temp.m_bit_array.swap(m_bit_array);
    return *this;
}

BitArray::BitArrayProxy BitArray::operator[](size_t idx)
{
    return BitArrayProxy(m_bit_array[idx / 8], static_cast<int>(idx % 8));
}

bool BitArray::operator[](size_t idx) const
{
    return ((m_bit_array[idx / 8] >> static_cast<int>(idx % 8)) & 1) == 1;
}
// ==================== BitArrayProxy ====================
BitArray::BitArrayProxy::BitArrayProxy(unsigned char& byte, int pos)
    : m_byte(byte), m_pos(pos)
{}


BitArray::BitArrayProxy::BitArrayProxy(const BitArrayProxy& other) : 
            m_byte(other.m_byte), m_pos(other.m_pos)
{
    
}
BitArray::BitArrayProxy::~BitArrayProxy(){}

BitArray::BitArrayProxy& BitArray::BitArrayProxy::operator=(const BitArrayProxy& other)
{
    return operator=(static_cast<bool>(other));
}

BitArray::BitArrayProxy& BitArray::BitArrayProxy::operator=(const bool val)
{
    if (val)
    {
        m_byte |= static_cast<unsigned char>(1 << m_pos);
    }
    else
    {
        m_byte &= static_cast<unsigned char>(~(1 << m_pos));
    }
    return *this;
}

BitArray::BitArrayProxy::operator bool() const
{
    return ((m_byte >> m_pos) & 1) == 1;
}


} /* namespace ilrd */

    
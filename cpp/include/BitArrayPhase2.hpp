#ifndef ILRD_RD175_BITARRAY_HPP
#define ILRD_RD175_BITARRAY_HPP

#include <stdexcept> /* std::out_of_range */
#include <cstdlib> /* size_t */
#include <cstring> /* strcpy */
#include <cassert> /*  assert  */
#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#include <numeric>
#include <climits>

namespace ilrd
{
static const size_t BYTE_SIZE = CHAR_BIT;

class OperatorXor
{
public:
    OperatorXor() : m_mask(0xFF) {}
    explicit OperatorXor(unsigned char mask) : m_mask(mask) {}

    unsigned char operator()(unsigned char byte) const
    {
        return byte ^ m_mask;
    }

    unsigned char operator()(unsigned char byte, const unsigned char other) const
    {
        return byte ^ other;
    }

private:
    unsigned char m_mask;
};

class OperatorOr
{
public:
    unsigned char operator()(unsigned char& byte, const unsigned char& other_byte)
    {
        return byte | other_byte;
    }
};

class OperatorAnd
{
public:
    unsigned char operator()(unsigned char& byte, const unsigned char& other_byte)
    {
        return byte & other_byte;
    }
};

class LeftShift
{
public:
    explicit LeftShift(size_t shifts) : m_shifts(shifts) {}

    unsigned char operator()(unsigned char& byte1, unsigned char& byte2)
    {
        return (byte1 >> m_shifts) | (byte2 << (BYTE_SIZE - m_shifts));
    }

private:
    size_t m_shifts;
};

inline const unsigned char* GetLut()
{
    static unsigned char lut[256];
    static bool is_initialized = false;

    if (!is_initialized)
    {
        for (size_t i = 0; i < 256; ++i)
        {
            unsigned char curr = static_cast<unsigned char>(i);
            size_t count = 0;
            while (curr != 0)
            {
                ++count;
                curr &= curr-1;
            }
            lut[i] = static_cast<unsigned char>(count);

        }
        is_initialized = true;
    }

    return lut;
}

template <size_t SIZE>
class BitArray
{
private:
    class BitArrayProxy;
    
public:
    BitArray();
    ~BitArray() noexcept = default;
    BitArray(const BitArray& other) = default;
    BitArray& operator=(const BitArray& other) = default;

    BitArrayProxy operator[](size_t idx) ;
    bool operator[](size_t idx) const;

    bool operator!=(const BitArray& other) const;
    bool operator==(const BitArray& other) const;

    BitArray& operator|=(const BitArray& other);
    BitArray& operator&=(const BitArray& other);
    BitArray& operator^=(const BitArray& other);
    BitArray& operator<<=(size_t shifts);

    BitArray& SetAll();
    BitArray& Set(size_t idx);
    BitArray& FlipAll();
    BitArray& Flip(size_t idx);
    bool Get(size_t idx) const;

    size_t Count() const;
    std::string to_string() const;

private:
    class BitArrayProxy
    {
    public:
        BitArrayProxy(unsigned char& byte, int pos);

        ~BitArrayProxy() = default;
        BitArrayProxy(const BitArrayProxy& other) = default;
        BitArrayProxy& operator=(const BitArrayProxy& other) = default;

        BitArrayProxy& operator=(bool val);
        operator bool() const;

        BitArrayProxy& operator|=(const BitArrayProxy& other);
        BitArrayProxy& operator&=(const BitArrayProxy& other);
        BitArrayProxy& operator^=(const BitArrayProxy& other);

    private:
        unsigned char& m_word;
        int m_pos;
    };

    void ResetLeftover();
    static const size_t NUM_BYTES = (SIZE + (BYTE_SIZE - 1)) / BYTE_SIZE;
    unsigned char m_bit_array[NUM_BYTES];

};

// ==================== BitArray ====================
template <size_t SIZE>
void BitArray<SIZE>::ResetLeftover()
{
    m_bit_array[NUM_BYTES - 1] &= ((1<<(SIZE % BYTE_SIZE))-1);
}

template <size_t SIZE>
BitArray<SIZE>::BitArray()
{
    std::fill(m_bit_array, m_bit_array + NUM_BYTES, 0);
}

template <size_t SIZE>
BitArray<SIZE>::~BitArray() noexcept
{
}

template <size_t SIZE>
BitArray<SIZE>::BitArray(const BitArray& other)
{
    std::copy(other.m_bit_array, other.m_bit_array + NUM_BYTES, m_bit_array);
}

template <size_t SIZE>
BitArray<SIZE>& BitArray<SIZE>::operator=(const BitArray& other)
{
    std::copy(other.m_bit_array, other.m_bit_array + NUM_BYTES, m_bit_array);
    return *this;
}

template <size_t SIZE>
typename BitArray<SIZE>::BitArrayProxy BitArray<SIZE>::operator[](size_t idx)
{
    if (idx < SIZE)
    {
        return BitArrayProxy(m_bit_array[idx / BYTE_SIZE], static_cast<int>(idx % BYTE_SIZE));
    }
    else
    {
        throw std::out_of_range("index out of bounds");
    }
}

template <size_t SIZE>
bool BitArray<SIZE>::operator[](size_t idx) const
{
    return (((m_bit_array[idx / BYTE_SIZE]) >> static_cast<int>(idx % BYTE_SIZE)) & 1) == 1;
}
// ==================== Phase 2 ====================
template <size_t SIZE>
BitArray<SIZE>& BitArray<SIZE>::operator<<=(size_t shifts)
{
    for (size_t i = 0; i < shifts / 8; i++)
    {
        std::transform(m_bit_array, m_bit_array + NUM_BYTES - 1, m_bit_array + 1, m_bit_array, LeftShift(8));
        m_bit_array[NUM_BYTES-1] >>= 8;
        /* code */
    }
    
    shifts %= 8;
    std::transform(m_bit_array, m_bit_array + NUM_BYTES - 1, m_bit_array + 1, m_bit_array, LeftShift(shifts));
    m_bit_array[NUM_BYTES-1] >>= shifts;

    ResetLeftover();    
    return *this;
}


template <size_t SIZE>
BitArray<SIZE>& BitArray<SIZE>::operator|=(const BitArray<SIZE>& other)
{
    std::transform(m_bit_array, m_bit_array + NUM_BYTES, other.m_bit_array, m_bit_array, OperatorOr());
    return *this;
}

template <size_t SIZE>
BitArray<SIZE>& BitArray<SIZE>::operator&=(const BitArray<SIZE>& other)
{
    std::transform(m_bit_array, m_bit_array + NUM_BYTES, other.m_bit_array, m_bit_array, OperatorAnd());
    return *this;
}

template <size_t SIZE>
BitArray<SIZE>& BitArray<SIZE>::operator^=(const BitArray<SIZE>& other)
{
    std::transform(m_bit_array, m_bit_array + NUM_BYTES, other.m_bit_array, m_bit_array, OperatorXor());
    return *this;
}


template <size_t SIZE>
bool BitArray<SIZE>::operator!=(const BitArray<SIZE>& other) const
{
    return !(*this == other);
}

template <size_t SIZE>
bool BitArray<SIZE>::operator==(const BitArray<SIZE>& other) const
{
    return std::equal(m_bit_array,m_bit_array + NUM_BYTES, other.m_bit_array);
}

template <size_t SIZE>
BitArray<SIZE>& BitArray<SIZE>::SetAll()
{
    std::fill(m_bit_array, m_bit_array + NUM_BYTES, 0xFF);
    ResetLeftover();
    return *this;
}

template <size_t SIZE>
BitArray<SIZE>& BitArray<SIZE>::Set(size_t idx)
{
    (*this)[idx] = 1;
    return *this;
}

template <size_t SIZE>
bool BitArray<SIZE>::Get(size_t idx) const
{
    if (idx < SIZE)
    {
        return bool((*this)[idx]);
    }
    else
    {
        throw std::out_of_range("index out of bounds");
    }
}
template <size_t SIZE>
BitArray<SIZE>& BitArray<SIZE>::FlipAll()
{
    std::transform(m_bit_array, m_bit_array + NUM_BYTES, m_bit_array, OperatorXor());
    ResetLeftover();
    return *this;
}

template <size_t SIZE>
BitArray<SIZE>& BitArray<SIZE>::Flip(size_t idx)
{
    if (idx < SIZE)
    {
        (*this)[idx] ^= 1;
        return *this;
    }
    else
    {
        throw std::out_of_range("index out of bounds");
    }
}

template <size_t SIZE>
size_t BitArray<SIZE>::Count() const
{
    return std::accumulate(m_bit_array, m_bit_array + NUM_BYTES, size_t(0),
        [](size_t sum, unsigned char byte)
        {
            return sum + static_cast<size_t>(GetLut()[byte]);
        });
}

template <size_t SIZE>
std::string BitArray<SIZE>::to_string() const
{
    std::string result(SIZE, '0');
    for (size_t i = 0; i < SIZE; i++)
    {
        result[i] = (*this)[i] ? '1' : '0';
    }
    
    return result;
}

template <size_t SIZE>
BitArray<SIZE>::BitArrayProxy::BitArrayProxy(unsigned char& byte, int pos)
    : m_word(byte), m_pos(pos)
{}

template <size_t SIZE>
BitArray<SIZE>::BitArrayProxy::BitArrayProxy(const BitArrayProxy& other) 
    : m_word(other.m_word), m_pos(other.m_pos)
{}

template <size_t SIZE>
BitArray<SIZE>::BitArrayProxy::~BitArrayProxy()
{}

template <size_t SIZE>
typename BitArray<SIZE>::BitArrayProxy& BitArray<SIZE>::BitArrayProxy::operator=(const BitArrayProxy& other)
{
    return operator=(bool(other));
}

template <size_t SIZE>
typename BitArray<SIZE>::BitArrayProxy& BitArray<SIZE>::BitArrayProxy::operator=(const bool val)
{
    if (val)
    {
        m_word |= static_cast<unsigned char>(1 << m_pos);
    }
    else
    {
        m_word &= static_cast<unsigned char>(~(1 << m_pos));
    }
    return *this;
}

template <size_t SIZE>
BitArray<SIZE>::BitArrayProxy::operator bool() const
{
    return ((m_word >> m_pos) & 1) == 1;
}

// ==================== Phase2 ====================
template <size_t SIZE>
typename BitArray<SIZE>::BitArrayProxy& BitArray<SIZE>::BitArrayProxy::operator|=(const BitArrayProxy& other)
{
    *this = bool(*this) | bool(other);
    return *this;
}

template <size_t SIZE>
typename BitArray<SIZE>::BitArrayProxy& BitArray<SIZE>::BitArrayProxy::operator&=(const BitArrayProxy& other)
{
    *this = bool(*this) & bool(other);
    return *this;
} 

template <size_t SIZE>
typename BitArray<SIZE>::BitArrayProxy& BitArray<SIZE>::BitArrayProxy::operator^=(const BitArrayProxy& other)
{
    *this = bool(*this) ^ bool(other);
    return *this;
}

} // namespace ilrd

#endif // ILRD_RD175_BITARRAY_HPP


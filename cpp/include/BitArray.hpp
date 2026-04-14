#ifndef ILRD_RD175_BITARRAY_HPP
#define ILRD_RD175_BITARRAY_HPP

#include <cstdlib> /* size_t */
#include <cstring> /* strcpy */
#include <cassert> /*  assert  */
#include <iostream>
#include <vector>

namespace ilrd
{
class BitArray
{
public:
    class BitArrayProxy;
    BitArray(size_t bit_count = 8);
    ~BitArray() noexcept;
    BitArray(const BitArray& other);
    BitArray& operator=(const BitArray& other);
    BitArrayProxy operator[](size_t idx) ;
    bool operator[](size_t idx) const;
    class BitArrayProxy
    {
    public:
        BitArrayProxy(unsigned char& byte, int pos);
        ~BitArrayProxy();
        BitArrayProxy(const BitArrayProxy& other);
        BitArrayProxy& operator=(const BitArrayProxy& other);

        BitArrayProxy& operator=(const bool val);
        operator bool() const;

    private:
        unsigned char& m_byte;
        int m_pos;

    };

private:
    std::vector<unsigned char> m_bit_array;
};

} // namespace ilrd

#endif // ILRD_RD175_BITARRAY_HPP
#ifndef ILRD_RD175_RCSTRING_HPP
#define ILRD_RD175_RCSTRING_HPP

#include <cstdlib> /* size_t */
#include <cstring> /* strcpy */
#include <cassert> /*  assert  */
#include <ostream>

namespace ilrd
{
class RCString;
std::ostream& operator<<(std::ostream& os, const RCString& s);

inline bool operator==(const RCString& lhs_, const RCString& rhs_);
inline bool operator!=(const RCString& lhs_, const RCString& rhs_);
inline bool operator<(const RCString& lhs_, const RCString& rhs_);
inline bool operator>(const RCString& lhs_, const RCString& rhs_);

class RCString
{
public:
    RCString(const char* str_ = "");
    RCString(const RCString& other);
    ~RCString();
    RCString& operator=(const RCString& other);

    inline const char* ToCstr() const;
    
    inline size_t Length() const;
    inline char operator[](size_t index) const;
    char& operator[](size_t index);
    inline size_t GetRef() const;
    
    private:
    void AddMe(const RCString& other);
    void RemoveMe();

    size_t* m_ref_count;
    char* m_cstr;
};

size_t RCString::GetRef() const
{
    return *m_ref_count;
}

const char* RCString::ToCstr() const
{
    return m_cstr;
}

size_t RCString::Length() const
{
    return strlen(m_cstr);
}

char RCString::operator[](size_t index) const 
{
    return m_cstr[index];
}

bool operator==(const RCString& lhs_, const RCString& rhs_)
{
    bool is_string_equal = (strcmp(lhs_.ToCstr(), rhs_.ToCstr()) == 0);
    return is_string_equal;
}

bool operator!=(const RCString& lhs_, const RCString& rhs_)
{
    return !(lhs_ == rhs_);
}

bool operator<(const RCString& lhs_, const RCString& rhs_)
{
    bool is_left_smaller = (strcmp(lhs_.ToCstr(), rhs_.ToCstr()) < 0);
    return is_left_smaller;
}

bool operator>(const RCString& lhs_, const RCString& rhs_)
{
    return (lhs_ != rhs_) && (!(lhs_ < rhs_));
}

} /* namespace ilrd  */

#endif /* ILRD_RD175_RCSTRING_HPP */





























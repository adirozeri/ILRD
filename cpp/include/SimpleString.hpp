#ifndef ILRD_RD175_STRING_HPP
#define ILRD_RD175_STRING_HPP

#include <cstdlib> /* size_t */
#include <cstring> /* strcpy */
#include <cassert> /*  assert  */

#include <ostream> 
namespace ilrd
{

class String
{
public:
    String(const char* cstr_ = "");
    String(const String& other_);
    ~String();
    String& operator=(const String& s_);

    inline const char* Cstr() const;
    inline size_t Length() const;

private:
    char* m_cstr;
};

inline bool operator==(const String& lhs_, const String& other_);
inline bool operator==(const String& lhs_, const char* other_);
inline bool operator>(const String& lhs_, const String& other_);
inline bool operator<(const String& lhs_, const String& other_);

inline bool operator==(const String& lhs_, const String& rhs_)
{
    return 0 == strcmp(lhs_.Cstr(), rhs_.Cstr());
}

inline bool operator==(const String& lhs_, const char* rhs_)
{
    assert(rhs_);
    return 0 == strcmp(lhs_.Cstr(), rhs_);
}

inline bool operator>(const String& lhs_, const String& rhs_)
{
    return strcmp(lhs_.Cstr(), rhs_.Cstr()) > 0;
}

inline bool operator<(const String& lhs_, const String& rhs_)
{
    return strcmp(lhs_.Cstr(), rhs_.Cstr()) < 0;

}

inline size_t String::Length() const
{
    return strlen(m_cstr);
}

inline const char* String::Cstr() const
{
    return this->m_cstr;
}

inline std::ostream& operator<<(std::ostream& os, const String& s)
{
    return os << s.Cstr();
}

} /* namespace ilrd  */

#endif /* ILRD_RD175_STRING_HPP */
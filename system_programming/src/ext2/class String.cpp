class String
{
public:
    String(const char* cstr_="");
    ~String();
    String(const String& other_str_);
    String& operator=(const String& other_str_);

    inline std::size_t Length() const;
    inline const char* Cstr() const;
    inline bool operator==(const String& other_) const;
    inline bool operator==(const char* other_) const;
    inline bool operator<(const String& other_) const;
    inline bool operator>(const String& other_) const;
    inline char& operator[](std::size_t index);
    inline const char& operator[](std::size_t index) const;

private:

    static char* CStrDup(const char* cstr);
    char* m_cstr;
};

// ==================== Magnificent Four ====================
String::String(const char* cstr_) : m_cstr(CStrDup(cstr_)){}
String::~String() {delete[] m_cstr;}
String::String(const String& other_str_) : m_cstr(CStrDup(other_str_.m_cstr)) {}
String& String::operator=(const String& other_str_)
{
    char* tmp = CStrDup(other_str_.m_cstr);
    delete[] m_cstr;
    m_cstr = tmp;

    return *this;
}
// ==================== Class members Functions ====================
std::size_t Length() const 
{
    return std::strlen(m_cstr);
}

const char* Cstr() const 
{
    return m_cstr;
}

bool operator==(const String& other_) const 
{
    return 0 == std::strcmp(this->m_cstr, other_.m_cstr);
}

bool operator==(const char* other_) const 
{
    return 0 == std::strcmp(this->m_cstr, other_);
}

bool operator<(const String& other_) const 
{
    return 0 >  std::strcmp(this->m_cstr, other_.m_cstr);
}

bool operator>(const String& other_) const 
{
    return 0 <  std::strcmp(this->m_cstr, other_.m_cstr);
}

const char& operator[](std::size_t index const 
{
    return m_cstr[index];
}

char& operator[](std::size_t index)
{
    return m_cstr[index];
}

// ==================== Private ====================
char* String::CStrDup(const char* cstr)
{
    const std::size_t len = std::strlen(cstr) + 1;
    char* new_cstr = new char[len];
    std::memcpy(new_cstr, cstr, len);

    return new_cstr;
}
// ==================== Overload Function ====================
std::ostream& operator<<(std::ostream& os_, const String& str_)
{
    return os_ << str_.Cstr();
}
std::istream& operator>>(std::istream& is_, String& str_)
{
    char* buffer = new char[4096];
    is_ >> buffer;
    str_ = buffer;
    delete[] buffer;
    return is_;
}




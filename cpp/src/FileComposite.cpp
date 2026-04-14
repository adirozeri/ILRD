#include <cstdlib> /* size_t */
#include <cstring> /* strcpy */
#include <cassert> /*  assert  */
#include <iostream>


#include "FileComposite.hpp"

namespace ilrd
{
// ==================== IFILE ====================

IFile::IFile(const char* name_) : m_name(StrDup(name_))
{

}

const char* IFile::StrDup(const char* str)
{
    size_t len = strlen(str) + 1;
    char* new_str = new char[len];
    memcpy(new_str, str, len);
    
    return new_str;
}

IFile::IFile(const IFile& other) : m_name(StrDup(other.m_name))
{

}

IFile::~IFile() throw()
{
    delete[] m_name;
}
// ==================== File ====================
File::File(const char* name_): IFile(name_)
{

}

void File::Print() const
{
    Print(1);
}

void File::Print(size_t k) const
{
    std::cout << std::string(k, ' ') << m_name << std::endl;
}

File::File(const File& other): IFile(other)
{

}

File* File::Clone() const
{
    return new File(*this);
}
// ==================== Direcory ====================

Directory::Directory(const char* name_) : IFile(name_)
{

}

Directory::~Directory() throw()
{
    
}

void Directory::Add(IFile* file_)
{
    m_files.push_front(file_);
}


void Directory::Remove(IFile* file_)
{
    m_files.remove(file_);
}
void Directory::Print() const
{
    Print(1);
}

void Directory::Print(size_t k) const
{
    // std::cout << std::string(k, ' ');
    
    std::cout << std::string(k, ' ') << m_name << std::endl;
    for (std::list<IFile*>::const_iterator it = m_files.begin(); it != m_files.end(); ++it)
    {
        (*it)->Print(4+k);
    }
}

Directory::Directory(const Directory& other) : IFile(other)
{
   
    for (std::list<IFile*>::const_iterator it = other.m_files.begin(); it != other.m_files.end(); ++it)
    {
        this->m_files.push_back((*it)->Clone());
    }
}


Directory* Directory::Clone() const
{
    return new Directory(*this);
}

} // namespace ilrd
#ifndef ILRD_RD175_FILECOMPOSITE_HPP
#define ILRD_RD175_FILECOMPOSITE_HPP

#include <cstdlib> /* size_t */
#include <cstring> /* strcpy */
#include <cassert> /*  assert  */
#include <iostream>
#include <list>

namespace ilrd
{

// ==================== IFILE ====================

class IFile
{
public:
    virtual ~IFile() throw();
    IFile(const char* name);
    
    virtual void Print() const = 0;
    virtual void Print(size_t k) const = 0;
    virtual IFile* Clone() const = 0;

protected:
    IFile(const IFile& other);
    const char* m_name;

private:
    static const char* StrDup(const char* str);
    IFile& operator=(const IFile& other);
};

// ==================== File ====================

class File : public IFile
{
public:
    File(const char* name_ = "file_");
    ~File() throw() {};
    
    void Print(size_t k) const;
    void Print() const;
    File* Clone() const;

protected:
    File(const File& other);

private:
    File& operator=(const File& other);
};

// ==================== Directory ====================

class Directory : public IFile
{
public:
    Directory(const char* name_ = "dir_");
    ~Directory() throw();

    void Add(IFile* file_);
    void Remove(IFile* file_);
    void Print(size_t k) const;
    void Print() const;
    Directory* Clone() const;


protected:
    Directory(const Directory& other);
    Directory& operator=(const Directory& other);
    
private:
    std::list<IFile*> m_files;
};

} // namespace ilrd

#endif // ILRD_RD175_FILECOMPOSITE_HPP
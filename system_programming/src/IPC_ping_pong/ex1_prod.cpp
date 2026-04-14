#include <iostream>
#include <semaphore.h>
#include <fcntl.h>
#include <string.h>
#include <unistd.h>

class SemSync
{
public:
    SemSync(const char* semname) : name(StrDup(semname))
    {
        sem = sem_open(semname, O_CREAT, 0644, 0);
    }
    ~SemSync() throw()
    {
        sem_close(sem);
        sem_unlink(name);
        delete[] name;
    }

    inline  int Wait()
    {
        return sem_wait(sem);
    }

    inline  int Post()
    {
        return sem_post(sem);
    }

    void GetValue()
    {
        int value;
        sem_getvalue(sem, &value);
        std::cout << "sem value" << value << std::endl;
    }

private:
    char* StrDup(const char* str)
    {
        size_t len = strlen(str) + 1;
        char* tmp = new char[len];
        strncpy(tmp, str, len);
        return tmp;
    }

    const char* name;
    sem_t* sem;
};

int main()
{
    const char* sem_send_ping_name = "/sem_send_ping";
    const char* sem_send_pong_name = "/sem_send_pong";

    SemSync sem_send_ping = SemSync(sem_send_ping_name);
    SemSync sem_send_pong = SemSync(sem_send_pong_name);

    int i = 0;
    while (i < 10)
    {
        std::cout << i << "Prod" << std::endl;
        sem_send_ping.Post();
        
        sem_send_pong.Wait();

        
        ++i;
    }
    
}
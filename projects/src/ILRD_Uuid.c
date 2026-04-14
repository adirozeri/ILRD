/******************************************************************************
File: ILRD_Uuid.c
Name: Adir Ozeri
Date: 05-11-2025
Reviewer: Nadav 
******************************************************************************/
#include <stdio.h> /* print */
#include <assert.h> /* assert */
#include <stdlib.h> /* malloc */
#include <string.h> /* strcmp strncpy */
#include <ifaddrs.h> /* getifaddr */
#include <arpa/inet.h> /* struct sockaddr_in */
#include <unistd.h> /* getpid */
#include <pthread.h> /* pthread_mutex_t */

#include "ILRD_Uuid.h"

#define SUCCESS 0
#define FAILURE 1

#define TRUE 1
#define FALSE 0
#define MATCHED 0

/* --- Global Variables --- */
static char* GetLocalIP(char* ip);
ilrd_uuid_t bad_uuid = {0};


ilrd_uuid_t GetILRD_UUID(void)
{
    ilrd_uuid_t uuid = {0};
    time_t timestamp;
    
    static size_t counter = 0;
    timestamp = time(NULL);
    if ((time_t)-1 == timestamp)
    {
        return bad_uuid;
    }
	
    
    uuid.counter = __sync_add_and_fetch(&counter, 1);
    
    uuid.pid = getpid();	
	if (NULL == GetLocalIP(uuid.ip))
	{
		return bad_uuid;
	}

		
	return uuid;
}



int ILRD_UUIDIsEqual(ilrd_uuid_t uuid1, ilrd_uuid_t uuid2)
{
	return ((uuid1.counter == uuid2.counter) &&
			(uuid1.pid == uuid2.pid) &&
			(uuid1.timestamp == uuid2.timestamp) &&
			(strcmp(uuid1.ip, uuid2.ip) == MATCHED));
	
}


static char* GetLocalIP(char* ip)
{
    struct ifaddrs* ifaddr = NULL;
    struct ifaddrs* ifa = NULL;
    struct sockaddr_in* addr = NULL;
    int found = 0;
    
    assert(NULL != ip);
    
    if (-1 == getifaddrs(&ifaddr))
    {
        return NULL;
    }
    
    for (ifa = ifaddr; NULL != ifa; ifa = ifa->ifa_next) 
    {
        if (NULL == ifa->ifa_addr || AF_INET != ifa->ifa_addr->sa_family) 
        {
            continue;
        }
        
        if (0 == strcmp(ifa->ifa_name, "lo"))
        {            
            continue;
        } 
        
        addr = (struct sockaddr_in*)ifa->ifa_addr;
        
        if (NULL != inet_ntop(AF_INET, &(addr->sin_addr), ip, INET_ADDRSTRLEN))
        {
            found = 1;
            break;
        }
    }
    
    freeifaddrs(ifaddr);
    
    return found ? ip : NULL;
}

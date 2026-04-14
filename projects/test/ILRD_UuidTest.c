
#include <stdio.h> /* printf() */
#include <assert.h> /* assert() */
/* #include <stdlib.h> */
#include "ILRD_Uuid.h"
#include <pthread.h> /* pthread_mutex_t */



#include <ifaddrs.h>  /* getifaddrs()  */



static void PrintUID(ilrd_uuid_t uid)
{
	/* printf("uid.counter = %lu uid.pid = %u\n",uid.counter, uid.pid); */
	printf("%lu\n",uid.counter);
}
pthread_mutex_t mutex;

static void* GetILRD_UUID_print()
{
	ilrd_uuid_t uid1;
	size_t i = 5000;
	while (i > 0)
	{
		uid1 = GetILRD_UUID();
		pthread_mutex_lock(&mutex);
		PrintUID(uid1);
		pthread_mutex_unlock(&mutex);
		--i;
	}
	return NULL;
}

int main()
{
	size_t i = 0;
	
	pthread_t threads[5];

	pthread_mutex_init(&mutex, NULL);

	for (i = 0; i < 5; i++)
	{
		pthread_create(&threads[i], NULL, GetILRD_UUID_print, NULL );
	}

	for (i = 0; i < 5; i++)
	{
		pthread_join(threads[i], NULL);
	}

	pthread_mutex_destroy(&mutex);
	
	return 0;
}
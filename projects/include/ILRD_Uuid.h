#ifndef __ILRD_UUID_H__
#define __ILRD_UUID_H__

#include <stddef.h> /* size_t */
#include <sys/types.h> /* pid_t */
#include <time.h> /* time_t */

typedef struct ILRD_UUID
{
    size_t counter;
    pid_t pid;
    time_t timestamp;
    char ip[50];
}ilrd_uuid_t;


/*0 initialized ilrd_uuid*/ 
extern ilrd_uuid_t bad_uuid;


/**
 * Function Name: GetILRD_UUID
 * 
 * Description:
 *   Creates a unique ilrd_uuid_t 
 * 
 *  Space Complexity: O(1)
 *  Time Complexity: O(1)
 * 
 * Returns:
 *   ilrd_uuid_t -  On Success -- a unique uuid, On Failure -- bad_uuid
 * 
 */
ilrd_uuid_t GetILRD_UUID(void);



/**
 * Function Name: ILRD_UUIDIsEqual
 * 
 * Description:
 *   Checks if two given ilrd_uuid are equal
 * 
 * Parameters:
 *   @param uuid1 - A uuid.
 *   @param uuid2 - A uuid.
 *
 *  Space Complexity: O(1)
 *  Time Complexity: O(1)
 * 
 * Returns:
 *   true (1) if the uuids are equal, false (0) otherwise
 * 
 */
int ILRD_UUIDIsEqual(const ilrd_uuid_t uuid1, const ilrd_uuid_t uuid2);




#endif /*__ILRD_UUID_H__*/
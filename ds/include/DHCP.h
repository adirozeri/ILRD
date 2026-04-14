#ifndef __DHCP_H__
#define __DHCP_H__

#include <stddef.h>

#define IP_BYTES 4

typedef unsigned char uchar_t;

typedef struct DHCP dhcp_t;

typedef enum
{
	SUCCESS = 0,
	FAILURE_WRONG_NET = 1,
	FAILURE_FULL = 2,
	FAILURE_ALLOC = 3,
	FAILURE_ALREADY_FREE = 4
}
dhcp_status_t;

dhcp_t* DHCPCreate(uchar_t net_addr[IP_BYTES], size_t subnet_mask_in_bits);

void DHCPDestroy(dhcp_t* dhcp);

dhcp_status_t DHCPAlloc(dhcp_t* dhcp, uchar_t ip_req[IP_BYTES], uchar_t out_ip_received[IP_BYTES]);

dhcp_status_t DHCPFree(dhcp_t* dhcp, uchar_t ip[IP_BYTES]);

size_t DHCPFreeCount(const dhcp_t* dhcp);

#endif /* __DHCP_H__ */
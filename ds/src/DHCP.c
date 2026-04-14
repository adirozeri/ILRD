/******************************************************************************
File: DHCP.c
Name: Adir Ozeri
Date: 08-12-2025
Reviewer: Daniel R
******************************************************************************/
#include <assert.h> /* assert */
#include <stdlib.h> /* malloc */
#include <math.h>
#include "DHCP.h"
#include "Trie.h"


#define TRUE 1
#define FALSE 0
#define MATCHED 0

#define IP_SIZE ((IP_BYTES) * (8))
#define MIN_SUBNET_MASK 1
#define MAX_SUBNET_MASK 31
#define NETWORK_ADDRESS 0
#define SHIFT_ONE_BIT 1

struct DHCP
{
    trie_t* trie;
    unsigned int net_address;
    size_t subnet_mask_in_bits;
};

/* Creates a bitmask with num_bits set bits */
static int CreateMask(size_t num_bits);

/* Splits 32-bit IP into 4-byte array */
static void Split(const unsigned int ip, uchar_t out_ip_received[IP_BYTES]);

/* Merges 4-byte array into 32-bit IP */
static unsigned int Merge(uchar_t ip_arr[IP_BYTES]);

/* Checks if IP matches network ID based on subnet mask */
static int MatchNetId(unsigned int net_address, unsigned int data, size_t mask);

dhcp_t* DHCPCreate(uchar_t net_addr[IP_BYTES], size_t subnet_mask_in_bits)
{
    dhcp_t* dhcp = NULL;

    unsigned int network_address = 0;
    unsigned int server_address = 0;
    unsigned int broadcast_address = 0;
    unsigned int out_ip = 0;
    int status = 0;

    assert(NULL != net_addr);
    assert(subnet_mask_in_bits >= MIN_SUBNET_MASK);
    assert(subnet_mask_in_bits <= MAX_SUBNET_MASK);

    dhcp = malloc(sizeof(dhcp_t));
    if (NULL == dhcp)
    {
        return NULL;
    }

    dhcp->trie = TrieCreate(IP_SIZE - subnet_mask_in_bits);
    if (NULL == dhcp->trie)
    {
        free(dhcp);
        return NULL;
    }
    
    dhcp->net_address = Merge(net_addr);
    dhcp->subnet_mask_in_bits = subnet_mask_in_bits;

    network_address = NETWORK_ADDRESS;
    server_address = CreateMask(IP_SIZE - subnet_mask_in_bits - 1) << SHIFT_ONE_BIT;
    broadcast_address = CreateMask(IP_SIZE - subnet_mask_in_bits);

    status = TrieInsert(dhcp->trie, network_address, &out_ip);
    if (SUCCESS != status)
    {
        TrieDestroy(dhcp->trie);
        free(dhcp);
        return NULL;
    }

    status = TrieInsert(dhcp->trie, server_address, &out_ip);
    if (SUCCESS != status)
    {
        TrieDestroy(dhcp->trie);
        free(dhcp);
        return NULL;
    }

    status = TrieInsert(dhcp->trie, broadcast_address, &out_ip);
    if (SUCCESS != status)
    {
        TrieDestroy(dhcp->trie);
        free(dhcp);
        return NULL;
    }

    return dhcp;
}

void DHCPDestroy(dhcp_t* dhcp)
{
    assert(NULL != dhcp);
    assert(NULL != dhcp->trie);

    TrieDestroy(dhcp->trie);
    free(dhcp);
}

dhcp_status_t DHCPAlloc(dhcp_t* dhcp, uchar_t ip_req[IP_BYTES], uchar_t out_ip_received[IP_BYTES])
{
    unsigned int ip = 0;
    int status = 0;
    unsigned int ip_from_trie = 0;
    unsigned int full_ip = 0;
    int is_match = 0;

    assert(NULL != dhcp);
    assert(NULL != dhcp->trie);
    assert(NULL != ip_req);
    assert(NULL != out_ip_received);

    ip = Merge(ip_req);
    
    is_match = MatchNetId(dhcp->net_address, ip, dhcp->subnet_mask_in_bits);
    if (TRUE != is_match)
    {
        return FAILURE_WRONG_NET;
    }
    
    status = TrieInsert(dhcp->trie, ip, &ip_from_trie);
    
    if (SUCCESS != status)
    {
        return status;  
    }

    full_ip = ((dhcp->net_address >> (IP_SIZE - dhcp->subnet_mask_in_bits)) << (IP_SIZE - dhcp->subnet_mask_in_bits)) | ip_from_trie;

    Split(full_ip, out_ip_received);

    return status;
}

dhcp_status_t DHCPFree(dhcp_t* dhcp, uchar_t ip[IP_BYTES])
{
    int merged_ip = 0;
    int stripped_ip = 0;
    int is_match = 0;
    
    assert(NULL != dhcp);
    assert(NULL != dhcp->trie);
    assert(NULL != ip);
    
    merged_ip = Merge(ip);
    
    is_match = MatchNetId(dhcp->net_address, merged_ip, dhcp->subnet_mask_in_bits);
    if (TRUE != is_match)
    {
        return FAILURE_WRONG_NET;
    }

    stripped_ip = (merged_ip << dhcp->subnet_mask_in_bits) >> dhcp->subnet_mask_in_bits;

    assert(NETWORK_ADDRESS != stripped_ip);
    assert((CreateMask(IP_SIZE - dhcp->subnet_mask_in_bits - 1) << SHIFT_ONE_BIT) != stripped_ip);
    assert(CreateMask(IP_SIZE - dhcp->subnet_mask_in_bits) != stripped_ip);
    
    return TrieRemove(dhcp->trie, stripped_ip);
}

size_t DHCPFreeCount(const dhcp_t* dhcp)
{
    assert(NULL != dhcp);
    assert(NULL != dhcp->trie);

    return pow(2, IP_SIZE - dhcp->subnet_mask_in_bits) - TrieCount(dhcp->trie);
}

static void Split(const unsigned int ip, uchar_t out_ip_received[IP_BYTES])
{
    assert(NULL != out_ip_received);

    out_ip_received[0] = (ip >> 24);
    out_ip_received[1] = (ip >> 16);
    out_ip_received[2] = (ip >> 8);
    out_ip_received[3] = (ip >> 0);
}

static unsigned int Merge(uchar_t ip_arr[IP_BYTES])
{
    unsigned int merged = 0;

    assert(NULL != ip_arr);

    merged = ip_arr[0];
    merged = (merged << 8) | ip_arr[1];
    merged = (merged << 8) | ip_arr[2];
    merged = (merged << 8) | ip_arr[3];

    return merged;
}

static int MatchNetId(unsigned int net_address, unsigned int data, size_t mask)
{
    return (net_address & (CreateMask(mask) << (IP_SIZE - mask))) == (data & (CreateMask(mask) << (IP_SIZE - mask)));
}

static int CreateMask(size_t num_bits)
{
    int mask = 1;
    size_t i = 0;

    for (i = 0; i < num_bits - 1; ++i)
    {
        mask = (mask << 1) | 1;
    }

    return mask;
}


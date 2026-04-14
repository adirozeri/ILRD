
#include <string.h> /* memcmp, memcpy */
#include <stdio.h> /* printf */
#include <assert.h> /* assert */

#include "DHCP.h"

#define GREEN "\033[48;5;2m"
#define RED "\033[48;5;1m"
#define MAGENTA "\033[48;5;13m"
#define RESET "\033[0m"

#define TEST_START(test_name) \
    printf("\033[48;5;13m" "Started " #test_name " \n" "\033[0m")

#define TEST_RESULT(test_name, failed_count) \
    printf((failed_count) ? "\033[48;5;1m" "Num of " #test_name " cases failed: %ld\n" "\033[0m" : \
                            "\033[48;5;2m" "All " #test_name " Tests Passed!\n" "\033[0m", (failed_count))

static int IPEquals(const uchar_t ip1[IP_BYTES], const uchar_t ip2[IP_BYTES])
{
    return 0 == memcmp(ip1, ip2, IP_BYTES);
}

static void PrintIP(const uchar_t ip[IP_BYTES])
{
    printf("%u.%u.%u.%u", ip[0], ip[1], ip[2], ip[3]);
}

static void TestDHCPCreate(void)
{
    dhcp_t* dhcp = NULL;
    size_t failed = 0;
    uchar_t net_addr[IP_BYTES] = {192, 168, 1, 0};
    size_t subnet_mask = 24;
    
    TEST_START(DHCPCreate);
    
    dhcp = DHCPCreate(net_addr, subnet_mask);
    if (NULL == dhcp)
    {
        ++failed;
    }
    
    DHCPDestroy(dhcp);
    
    TEST_RESULT(DHCPCreate, failed);
}

static void TestDHCPAllocBasic(void)
{
    dhcp_t* dhcp = NULL;
    size_t failed = 0;
    uchar_t net_addr[IP_BYTES] = {192, 168, 111, 0};
    uchar_t ip_req[IP_BYTES] = {192, 168, 111, 50};
    uchar_t out_ip[IP_BYTES] = {0, 0, 0, 0};
    dhcp_status_t status = SUCCESS;
    
    TEST_START(TestDHCPAllocBasic);
    
    dhcp = DHCPCreate(net_addr, 24);
    
    status = DHCPAlloc(dhcp, ip_req, out_ip);
    if (SUCCESS != status)
    {
        ++failed;
    }
    
    if (!IPEquals(out_ip, ip_req))
    {
        ++failed;
    }
    
    DHCPDestroy(dhcp);
    
    TEST_RESULT(TestDHCPAllocBasic, failed);
}

static void TestDHCPAllocReservedAddresses(void)
{
    dhcp_t* dhcp = NULL;
    size_t failed = 0;
    uchar_t net_addr[IP_BYTES] = {192, 168, 111, 0};
    uchar_t network_addr[IP_BYTES] = {192, 168, 111, 0};
    uchar_t server_addr[IP_BYTES] = {192, 168, 111, 254};
    uchar_t broadcast_addr[IP_BYTES] = {192, 168, 111, 255};
    uchar_t out_ip[IP_BYTES] = {0, 0, 0, 0};
    dhcp_status_t status = SUCCESS;
    
    TEST_START(DHCPAllocReservedAddresses);
    
    dhcp = DHCPCreate(net_addr, 24);
    
    status = DHCPAlloc(dhcp, network_addr, out_ip);
    if (SUCCESS == status && IPEquals(out_ip, network_addr))
    {
        ++failed;
    }

    status = DHCPAlloc(dhcp, server_addr, out_ip);
    if (SUCCESS == status && IPEquals(out_ip, server_addr))
    {
        ++failed;
    }
    
    status = DHCPAlloc(dhcp, broadcast_addr, out_ip);
    if (SUCCESS == status && IPEquals(out_ip, broadcast_addr))
    {
        ++failed;
    }
    
    DHCPDestroy(dhcp);
    
    TEST_RESULT(DHCPAllocReservedAddresses, failed);
}

static void TestDHCPAllocWrongNetwork(void)
{
    dhcp_t* dhcp = NULL;
    size_t failed = 0;
    uchar_t net_addr[IP_BYTES] = {192, 168, 111, 0};
    uchar_t wrong_net_ip[IP_BYTES] = {192, 168, 110, 50};
    uchar_t out_ip[IP_BYTES] = {0, 0, 0, 0};
    dhcp_status_t status = SUCCESS;
    
    TEST_START(DHCPAllocWrongNetwork);
    
    dhcp = DHCPCreate(net_addr, 24);
    
    status = DHCPAlloc(dhcp, wrong_net_ip, out_ip);
    if (FAILURE_WRONG_NET != status)
    {
        ++failed;
    }
    
    DHCPDestroy(dhcp);
    
    TEST_RESULT(DHCPAllocWrongNetwork, failed);
}

static void TestDHCPFree(void)
{
    dhcp_t* dhcp = NULL;
    size_t failed = 0;
    uchar_t net_addr[IP_BYTES] = {192, 168, 111, 0};
    uchar_t ip_req[IP_BYTES] = {192, 168, 111, 50};
    uchar_t out_ip[IP_BYTES] = {0, 0, 0, 0};
    dhcp_status_t status = SUCCESS;
    size_t count_before = 0;
    size_t count_after = 0;
    
    TEST_START(DHCPFree);
    
    dhcp = DHCPCreate(net_addr, 24);
    
    count_before = DHCPFreeCount(dhcp);
    
    status = DHCPAlloc(dhcp, ip_req, out_ip);
    if (SUCCESS != status)
    {
        ++failed;
    }
    
    status = DHCPFree(dhcp, out_ip);
    if (SUCCESS != status)
    {
        ++failed;
    }
    
    count_after = DHCPFreeCount(dhcp);
    
    if (count_before != count_after)
    {
        ++failed;
    }
    
    DHCPDestroy(dhcp);
    
    TEST_RESULT(DHCPFree, failed);
}

static void TestDHCPFreeAlreadyFree(void)
{
    dhcp_t* dhcp = NULL;
    size_t failed = 0;
    uchar_t net_addr[IP_BYTES] = {192, 168, 111, 0};
    uchar_t ip[IP_BYTES] = {192, 168, 111, 50};
    dhcp_status_t status = SUCCESS;
    
    TEST_START(DHCPFreeAlreadyFree);
    
    dhcp = DHCPCreate(net_addr, 24);
    
    status = DHCPFree(dhcp, ip);
    if (FAILURE_ALREADY_FREE != status)
    {
        ++failed;
    }
    
    DHCPDestroy(dhcp);
    
    TEST_RESULT(DHCPFreeAlreadyFree, failed);
}

static void TestDHCPFreeCount(void)
{
    dhcp_t* dhcp = NULL;
    size_t failed = 0;
    uchar_t net_addr[IP_BYTES] = {192, 168, 111, 0};
    uchar_t ip_req[IP_BYTES] = {192, 168, 111, 0};
    uchar_t out_ip1[IP_BYTES] = {0, 0, 0, 0};
    uchar_t out_ip2[IP_BYTES] = {0, 0, 0, 0};
    size_t initial_count = 0;
    size_t count_after_alloc = 0;
    
    TEST_START(DHCPFreeCount);
    
    dhcp = DHCPCreate(net_addr, 24);
    
    initial_count = DHCPFreeCount(dhcp);
    
    DHCPAlloc(dhcp, ip_req, out_ip1);
    count_after_alloc = DHCPFreeCount(dhcp);
    
    if (count_after_alloc != initial_count - 1)
    {
        ++failed;
    }
    
    DHCPAlloc(dhcp, ip_req, out_ip2);
    count_after_alloc = DHCPFreeCount(dhcp);
    
    if (count_after_alloc != initial_count - 2)
    {
         ++failed;
    }
    
    DHCPDestroy(dhcp);
    
    TEST_RESULT(DHCPFreeCount, failed);
}

static void TestDHCPAllocPreferredTaken(void)
{
    dhcp_t* dhcp = NULL;
    size_t failed = 0;
    uchar_t net_addr[IP_BYTES] = {192, 168, 111, 0};
    uchar_t ip_req[IP_BYTES] = {192, 168, 111, 50};
    uchar_t out_ip1[IP_BYTES] = {0, 0, 0, 0};
    uchar_t out_ip2[IP_BYTES] = {0, 0, 0, 0};
    dhcp_status_t status = SUCCESS;
    
    TEST_START(DHCPAllocPreferredTaken);
    
    dhcp = DHCPCreate(net_addr, 24);
    
    status = DHCPAlloc(dhcp, ip_req, out_ip1);
    if (SUCCESS != status || !IPEquals(out_ip1, ip_req))
    {
        ++failed;
    }
    
    status = DHCPAlloc(dhcp, ip_req, out_ip2);
    if (SUCCESS != status)
    {
        ++failed;
    }
    
    if (IPEquals(out_ip1, out_ip2))
    {
        ++failed;
    }
    
    DHCPDestroy(dhcp);
    
    TEST_RESULT(DHCPAllocPreferredTaken, failed);
}

static void TestDHCPMultipleAllocFree(void)
{
    dhcp_t* dhcp = NULL;
    size_t failed = 0;
    uchar_t net_addr[IP_BYTES] = {192, 168, 111, 0};
    uchar_t ip_req[IP_BYTES] = {192, 168, 111, 0};
    uchar_t allocated_ips[10][IP_BYTES];
    size_t i = 0;
    dhcp_status_t status = SUCCESS;
    size_t initial_count = 0;
    size_t final_count = 0;
    
    TEST_START(DHCPMultipleAllocFree);
    
    dhcp = DHCPCreate(net_addr, 24);
    
    initial_count = DHCPFreeCount(dhcp);
    
    for (i = 0; i < 10; ++i)
    {
        status = DHCPAlloc(dhcp, ip_req, allocated_ips[i]);
        if (SUCCESS != status)
        {
            ++failed;
        }
    }
    
    for (i = 0; i < 10; ++i)
    {
        status = DHCPFree(dhcp, allocated_ips[i]);
        if (SUCCESS != status)
        {
            ++failed;
        }
    }
    
    final_count = DHCPFreeCount(dhcp);
    
    if (initial_count != final_count)
    {
        ++failed;
    }
    
    DHCPDestroy(dhcp);
    
    TEST_RESULT(DHCPMultipleAllocFree, failed);
}



int main(void)
{

    TestDHCPMultipleAllocFree();
    TestDHCPAllocPreferredTaken();
    TestDHCPFreeCount();
    TestDHCPFreeAlreadyFree();
    TestDHCPFree();
    TestDHCPAllocWrongNetwork();
    TestDHCPCreate();
    TestDHCPAllocBasic();
    
    TestDHCPAllocReservedAddresses();
    
    return 0;
}
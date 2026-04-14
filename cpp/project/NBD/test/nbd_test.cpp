/*
 * nbd_test.cpp
 *
 * Standalone smoke test for the NBD API.
 * Backs the nbd device with a flat heap array, exactly like busexmp does,
 * but using our new NBD::Init / ReceiveRequest / SendResponse API.
 *
 * Build:
 *   g++ -std=c++11 -Wall -Wextra -g nbd_test.cpp nbd.cpp -o nbd_test
 *
 * Run (needs root and a loaded nbd kernel module):
 *   sudo ./nbd_test /dev/nbd0
 */

#include "nbd.hpp"

#include <linux/nbd.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace ilrd;

static const uint64_t DEVICE_SIZE = 128 * 1024 * 1024; /* 128 MiB */

int main(int argc, char* argv[])
{
    int sk = 0;
    char* storage = NULL;

    if (argc < 2)
    {
        fprintf(stderr, "usage: %s /dev/nbdX\n", argv[0]);
        return EXIT_FAILURE;
    }

    storage = new char[DEVICE_SIZE]();  /* zero-initialised */

    sk = NBD::Init(argv[1], DEVICE_SIZE);
    if (sk == -1)
    {
        fprintf(stderr, "NBD::Init failed\n");
        delete[] storage;
        return EXIT_FAILURE;
    }

    fprintf(stderr, "nbd device ready on fd %d, entering request loop\n", sk);

    for (;;)
    {
        NbdRequest req = NBD::ReceiveRequest(sk);

        switch (req.cmd)
        {
        case NBD_CMD_READ:
            fprintf(stderr, "READ  offset=%lu len=%u\n", req.offset, req.length);
            NBD::SendResponse(sk,
                              req.handle,
                              0,
                              storage + req.offset,
                              req.length);
            break;

        case NBD_CMD_WRITE:
            fprintf(stderr, "WRITE offset=%lu len=%u\n", req.offset, req.length);
            memcpy(storage + req.offset, req.write_data, req.length);
            delete[] req.write_data;
            req.write_data = NULL;
            NBD::SendResponse(sk, req.handle, 0, NULL, 0);
            break;

        case NBD_CMD_DISC:
            fprintf(stderr, "DISC  received, shutting down\n");
            delete[] storage;
            return EXIT_SUCCESS;

        default:
            /* Flush, trim, and any other commands: acknowledge with no error. */
            NBD::SendResponse(sk, req.handle, 0, NULL, 0);
            break;
        }
    }
}
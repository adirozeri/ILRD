#ifndef ILRD_RD54_NBD_HPP
#define ILRD_RD54_NBD_HPP

#include <cstddef>      /* size_t */
#include <cstdint>      /* uint32_t, uint64_t */

namespace ilrd
{

/*
 * Describes one request decoded from the NBD socket.
 * cmd is NBD_CMD_READ, NBD_CMD_WRITE, NBD_CMD_DISC, etc.
 */
struct NbdRequest
{
    uint32_t cmd;
    uint64_t offset;
    uint32_t length;
    char     handle[8];  /* opaque cookie echoed back in the reply */
    char*    write_data; /* non-null only for NBD_CMD_WRITE; caller must free */
};


class NBD
{
public:
    static int Init(const char* dev_path, uint64_t size_bytes);
    static NbdRequest ReceiveRequest(int sk);
    static void SendResponse(int sk,
                             const char* handle,
                             uint32_t    error,
                             const char* data,
                             uint32_t    data_len);
private:
    NBD();  /* not instantiable */
};

} /* namespace ilrd */

#endif /* ILRD_RD54_NBD_HPP */
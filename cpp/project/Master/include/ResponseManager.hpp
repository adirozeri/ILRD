#ifndef ILRD_RD175_RESPONSERMANAGER_HPP
#define ILRD_RD175_RESPONSERMANAGER_HPP

#include <unordered_map>
#include <cstdint>
#include "UID.hpp"
#include "IListener.hpp"

namespace ilrd
{
class ResponseManager
{
public:
	enum STATUS {SUCCESS , FAIL , NO_RESPONSE_YET};

	void UdpCallback(int fd, IListener::Mode mode);

	void SetStatus(UID uid, STATUS status, uint64_t  nbd_request_id);

    STATUS GetStatus(UID uid);

    uint64_t GetNBDRequestId(UID uid);


private:
    std::unordered_map<size_t, std::pair<STATUS, uint64_t>> m_response_map;
};

} // namespace ilrd

#endif // ILRD_RD175_RESPONSERMANAGER_HPP
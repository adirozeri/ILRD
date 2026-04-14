#include <functional>
#include <string>
#include <cerrno>

#include "MasterCommands.hpp"
#include "MasterArgs.hpp"
#include "Handleton.hpp"
#include "RaidManager.hpp"
#include "MinionProxy.hpp"
#include "ResponseProxy.hpp"
#include "UID.hpp"
#include "NBDProxy.hpp"
#include "Logger.hpp"
#include "Singleton.hpp"

namespace ilrd
{

std::unique_ptr<ICommand::WaitForResponseParams> ReadCommand::Execute(std::shared_ptr<IKeyArgs> args)
{
    Singleton<Logger>::GetInstance()->Log(Message::INFO,"[ReadCommand::Execute]: Execute called");

    std::shared_ptr<ReadArgs> read_args = std::static_pointer_cast<ReadArgs>(args);
    if (nullptr == read_args)
    {
        Singleton<Logger>::GetInstance()->Log(Message::ERROR,"[ReadCommand::Execute]: null args");
        return nullptr;
    }

    std::pair<std::shared_ptr<MinionProxy>, size_t> minion_and_offset[2];
    Handleton<RaidManager>::GetInstance()->GetMinionAndOffset(read_args->GetOffset(), minion_and_offset);

    std::shared_ptr<MinionProxy> minion = minion_and_offset[0].first;
    if (nullptr == minion)
    {
        Singleton<Logger>::GetInstance()->Log(Message::ERROR,"[ReadCommand::Execute]: null MinionProxy");
        return nullptr;
    }

    UID uid;
    size_t nbd_request_id = read_args->GetNBDRequestId();
    Handleton<ResponseProxy>::GetInstance()->RegisterUID(uid, nbd_request_id);

    Singleton<Logger>::GetInstance()->Log(Message::INFO,"[ReadCommand::Execute]: registered UID=" + std::to_string(uid.GetUID()) +" NBDRequestId=" + std::to_string(read_args->GetNBDRequestId()));

    minion->Read(minion_and_offset[0].second, read_args->GetLength(), uid);

    // need to put here async injetin and return it

    Singleton<Logger>::GetInstance()->Log(Message::INFO,
        "[ReadCommand::Execute]: sent read to minion UID=" +
        std::to_string(uid.GetUID()) +
        " minion_offset=" + std::to_string(minion_and_offset[0].second) +
        " length=" + std::to_string(read_args->GetLength()));

    std::function<bool()> poll_func = [uid, counter = size_t(0)]() mutable
    {
        ResponseProxy* rp = Handleton<ResponseProxy>::GetInstance();

        if (!rp->Contains(uid)) 
        {
            Singleton<Logger>::GetInstance()->Log(Message::INFO,
                "[ReadCommand::ReadLambda]: response received for UID=" +
                std::to_string(uid.GetUID()));
            return STOP_POLLING;
        }

        ++counter;
        if (counter < POLL_MAX_RETRIES)
        {
            return KEEP_POLLING;
            Singleton<Logger>::GetInstance()->Log(Message::INFO,
                "[ReadCommand::ReadLambda]: polling for response UID=" +
                std::to_string(uid.GetUID()) +
                " attempt " + std::to_string(counter));
        }

        rp->HandleTimeout(uid);
        Singleton<Logger>::GetInstance()->Log(Message::ERROR,
            "[ReadCommand::ReadLambda]: max polling attempts reached for UID=" +
            std::to_string(uid.GetUID()) +
            ", handling timeout");

        return STOP_POLLING;
    };

    return std::make_unique<ICommand::WaitForResponseParams>(poll_func,std::chrono::seconds(POLL_INTERVAL_SECONDS));
}

static void SendWriteToMinion(std::shared_ptr<MinionProxy> minion,
                               size_t offset,
                               std::shared_ptr<WriteArgs> write_args,
                               UID& out_uid)
{
    minion->Write(offset,
                  write_args->GetLength(),
                  write_args->GetBuffer(),
                  out_uid);
}

std::unique_ptr<ICommand::WaitForResponseParams> WriteCommand::Execute(std::shared_ptr<IKeyArgs> args)
{
    Singleton<Logger>::GetInstance()->Log(Message::INFO,
        "[WriteCommand::Execute]: Execute called");

    std::shared_ptr<WriteArgs> write_args = std::static_pointer_cast<WriteArgs>(args);
    if (nullptr == write_args)
    {
        Singleton<Logger>::GetInstance()->Log(Message::ERROR,
            "[WriteCommand::Execute]: null args");
        return nullptr;
    }

    std::pair<std::shared_ptr<MinionProxy>, size_t> minion_and_offset[2];
    Handleton<RaidManager>::GetInstance()->GetMinionAndOffset(
        write_args->GetOffset(), minion_and_offset);

    UID primary_uid;
    Handleton<ResponseProxy>::GetInstance()->RegisterUID(
        primary_uid, write_args->GetNBDRequestId());

    SendWriteToMinion(minion_and_offset[0].first,
                      minion_and_offset[0].second,
                      write_args,
                      primary_uid);

    Singleton<Logger>::GetInstance()->Log(Message::INFO,
        "[WriteCommand::Execute]: sent write to primary UID=" +
        std::to_string(primary_uid.GetUID()) +
        " NBDRequestId=" + std::to_string(write_args->GetNBDRequestId()));

    UID backup_uid;
    SendWriteToMinion(minion_and_offset[1].first,
                      minion_and_offset[1].second,
                      write_args,
                      backup_uid);

    Singleton<Logger>::GetInstance()->Log(Message::INFO,
        "[WriteCommand::Execute]: sent write to backup UID=" +
        std::to_string(backup_uid.GetUID()) +
        " NBDRequestId=" + std::to_string(write_args->GetNBDRequestId()));
    
    std::function<bool()> poll_func = [primary_uid, counter = size_t(0)]() mutable
    {
        ResponseProxy* rp = Handleton<ResponseProxy>::GetInstance();

        if (!rp->Contains(primary_uid)) 
        {
            Singleton<Logger>::GetInstance()->Log(Message::INFO,
                "[WriteCommand::ReadLambda]: response received for UID=" +
                std::to_string(primary_uid.GetUID()));
            return STOP_POLLING;
        }

        ++counter;
        if (counter < POLL_MAX_RETRIES)
        {
            return KEEP_POLLING;
            Singleton<Logger>::GetInstance()->Log(Message::INFO,
                "[WriteCommand::ReadLambda]: polling for response UID=" +
                std::to_string(primary_uid.GetUID()) +
                " attempt " + std::to_string(counter));
        }

        rp->HandleTimeout(primary_uid);
        Singleton<Logger>::GetInstance()->Log(Message::ERROR,
            "[WriteCommand::ReadLambda]: max polling attempts reached for UID=" +
            std::to_string(primary_uid.GetUID()) +
            ", handling timeout");

        return STOP_POLLING;
    };

    return std::make_unique<ICommand::WaitForResponseParams>(poll_func,std::chrono::seconds(POLL_INTERVAL_SECONDS));
    
}
} /* namespace ilrd */
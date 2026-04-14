#ifndef ILRD_RD175_MASTERCOMMANDS_HPP
#define ILRD_RD175_MASTERCOMMANDS_HPP

#include <functional>
#include <memory>

#include "ICommand.hpp"

namespace ilrd
{
static const size_t POLL_MAX_RETRIES = 10;
static const size_t POLL_INTERVAL_SECONDS = 1;


class ReadCommand : public ICommand
{
public:
	virtual std::unique_ptr<WaitForResponseParams> Execute(std::shared_ptr<IKeyArgs> args);
};


class WriteCommand : public ICommand
{
	// Similar to ReadCommand, only send to two minions, and in AsyncInjection check for responses from 2 minions.
public:
	virtual std::unique_ptr<WaitForResponseParams> Execute(std::shared_ptr<IKeyArgs> args);

};

class ParseReadResponseCommand : public ICommand
{
public:
    virtual std::unique_ptr<ICommand::WaitForResponseParams> Execute(std::shared_ptr<IKeyArgs> args) ;
};

class ParseWriteResponseCommand : public ICommand
{
public:
    virtual std::unique_ptr<ICommand::WaitForResponseParams> Execute(std::shared_ptr<IKeyArgs> args) ;
};

} // namespace ilrd

#endif // ILRD_RD175_MASTERCOMMANDS_HPP
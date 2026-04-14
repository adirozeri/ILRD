#include <cstdlib> /* size_t */
#include <cstring> /* strcpy */
#include <cassert> /*  assert  */
#include <iostream>
#include <memory>

#include "AMessageHeader.hpp"
#include "Messages.hpp"
#include "UID.hpp"
#include "Handleton.hpp"
#include "Factory.hpp"

using namespace ilrd;
std::shared_ptr<AMessageHeader> CreateReadClass()
{
    return std::make_shared<ReadMessage>(0, 0, UID());
}
MESSAGE_TYPE GetMessageType(char* buffer)
{
    return *reinterpret_cast<MESSAGE_TYPE*>(buffer + sizeof(size_t));
}

size_t GetMessageSize(char* buffer)
{
    return *reinterpret_cast<size_t*>(buffer);
}

int main()
{
    // buffer |size|tyoe|offset|length

    // create factory: Add (CreateReadClass, READ) and (CreateWriteClass, WRITE)
    typedef Factory<AMessageHeader, int> MessageFactory;
    MessageFactory* messages_factory = Handleton<MessageFactory>::GetInstance();
    messages_factory->Add(MESSAGE_TYPE::READ, CreateReadClass);

    std::cout << "starting serialization test" << std::endl;

    //Create a class to copy
    UID uid;
    AMessageHeader* a = new ReadMessage(123, 456, uid);
    
    //Create buffer from example class
    char* fd_buffer = new char[500];
    a->ToBuffer(fd_buffer);

    //Get buffer size
    size_t b_size = GetMessageSize(fd_buffer);

    // create buffer of class
    char* class_buffer = new char[b_size];
    a->ToBuffer(class_buffer);
    class_buffer += sizeof(size_t);

    //create a cakass from same type
    MESSAGE_TYPE b_type = *reinterpret_cast<MESSAGE_TYPE*>(class_buffer);
    std::shared_ptr<AMessageHeader> b_message = messages_factory->Create(b_type);

    //copy buffer to new class
    b_message->FromBuffer(class_buffer);

    //Test that the valuse have been copies correctly
    std::cout << "a offset: " << static_cast<ReadMessage*>(a)->GetOffset() << std::endl;
    std::cout << "b offset: " << static_pointer_cast<ReadMessage>(b_message)->GetOffset() << std::endl;

    std::cout << "a UID: " << static_cast<ReadMessage*>(a)->GetUID() << std::endl;
    std::cout << "b UID: " << static_pointer_cast<ReadMessage>(b_message)->GetUID() << std::endl;

    return 0;
}
/* 
clear;g++ -std=c++23 -O2 \
-I./include \
-I./project/Master/include \
src/Factory.cpp \
project/Master/src/MasterHandletonImplementer.cpp \
project/Master/src/RaidManager.cpp \
project/Master/src/MinionProxy.cpp \
project/Framework/test/SerializeTest.cpp \
-o project/debug/serialize_test_exe \
&& project/debug/serialize_test_exe
*/
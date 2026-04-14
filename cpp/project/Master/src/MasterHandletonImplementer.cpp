#define I_AM_THE_HANDLETON_IMPLEMENTER
#include "Handleton.hpp"
// #include "ResponseManager.hpp"
#include "RaidManager.hpp"
#include "Factory.hpp"
#include "AMessageHeader.hpp"
#include "ResponseProxy.hpp"
#include "NBDProxy.hpp"

namespace ilrd
{
INSTANTIATE_HANDLETON(ResponseProxy);
INSTANTIATE_HANDLETON(NBDProxy);

INSTANTIATE_HANDLETON(RaidManager);

typedef Factory<AMessageHeader, int> MessageFactory;
INSTANTIATE_HANDLETON(MessageFactory);
}
    

/* 
g++ -fPIC -shared \
-I./include \
-I./project/Utils/include \
-I./project/Framework/include \
-I./project/Master/include \
-I./project/NBD/include \
-o libmasterhandleton.so \
/home/adir/git/cpp/project/Master/src/MasterHandletonImplementer.cpp

*/





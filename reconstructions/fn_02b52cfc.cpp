#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_104872e0, data_104872e4, data_101af250,
                            Token, data_10485e9c, data_10486518, data_101af240,
                            Token, data_10485e98, data_1048652c, data_101af230);

extern "C" bool fn_02b52cfc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10487318, data_10487314, data_10015f80,
                            Token, data_10485e9c, data_10486518, data_10015f60,
                            Token, data_10485e98, data_1048652c, data_10015f40);

extern "C" bool fn_020bd454(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

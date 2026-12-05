#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_104868d4, data_1048b0b8, data_100c0fd4,
                            Token, data_104868d0, data_104868cc, data_100c0fc4,
                            Token, data_104862fc, data_104868c8, data_100c0fb4);

extern "C" bool fn_0247f980(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

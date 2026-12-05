#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_104867d8, data_104928e0, data_102fced8,
                            Token, data_104865a4, data_10492314, data_102fcec8,
                            Token, data_10485d40, data_10492348, data_102fcea8);

extern "C" bool fn_036257d4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

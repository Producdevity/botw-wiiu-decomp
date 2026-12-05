#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_104875ec, data_104875f0, data_1001af50,
                            Token, data_10485ed4, data_10486d3c, data_1001af40,
                            Token, data_10485ed0, data_10486d38, data_1001af30);

extern "C" bool fn_020da2b4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_104918f4, data_10491e20, data_1021e6a4,
                            Token, data_104918a0, data_10491dcc, data_1021e694,
                            Token, data_1049189c, data_10491dc8, data_1021e3d4);

extern "C" bool fn_02ee9708(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

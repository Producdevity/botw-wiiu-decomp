#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048a190, data_1048a194, data_10090a90,
                            Token, data_10485ed4, data_10486d3c, data_10090a70,
                            Token, data_10485ed0, data_10486d38, data_10090a60);

extern "C" bool fn_02369dac(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

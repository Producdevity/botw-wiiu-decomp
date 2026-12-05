#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10486d58, data_10486d54, data_1000a9e0,
                            Token, data_10485ed4, data_10486d3c, data_1000a948,
                            Token, data_10485ed0, data_10486d38, data_1000a938);

extern "C" bool fn_0206a7f8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

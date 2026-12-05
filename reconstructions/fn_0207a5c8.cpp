#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10486f18, data_10486f14, data_1000d81c,
                            Token, data_10485ed4, data_10486d3c, data_1000d80c,
                            Token, data_10485ed0, data_10486d38, data_1000d7fc);

extern "C" bool fn_0207a5c8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

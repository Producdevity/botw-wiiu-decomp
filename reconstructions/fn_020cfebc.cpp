#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10487540, data_10487544, data_1001953c,
                            Token, data_10485ed4, data_10486d3c, data_1001952c,
                            Token, data_10485ed0, data_10486d38, data_1001951c);

extern "C" bool fn_020cfebc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

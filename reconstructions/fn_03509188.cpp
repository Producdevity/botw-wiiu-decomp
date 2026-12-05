#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_104900f8, data_10494088, data_102d2f38,
                            Token, data_10485ed4, data_10486d3c, data_102d2f28,
                            Token, data_10485ed0, data_10486d38, data_102d2f18);

extern "C" bool fn_03509188(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

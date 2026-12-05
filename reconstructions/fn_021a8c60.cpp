#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_104883cc, data_104883d0, data_1003ebfc,
                            Token, data_10485ed4, data_10486d3c, data_1003ebec,
                            Token, data_10485ed0, data_10486d38, data_1003ebdc);

extern "C" bool fn_021a8c60(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_104885f0, data_104885f4, data_1004528c,
                            Token, data_10485ed4, data_10486d3c, data_1004527c,
                            Token, data_10485ed0, data_10486d38, data_1004526c);

extern "C" bool fn_021cc888(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

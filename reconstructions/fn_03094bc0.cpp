#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10485f18, data_10492350, data_1025f0ec,
                            Token, data_10485f14, data_1049234c, data_1025f0cc,
                            Token, data_10485f10, data_10491608, data_1025efec);

extern "C" bool fn_03094bc0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

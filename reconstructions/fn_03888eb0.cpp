#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10485f00, data_10491374, data_1032c5e8,
                            Token, data_10485ef8, data_10491370, data_1032c5c8,
                            Token, data_10485ef4, data_10491324, data_1032c540);

extern "C" bool fn_03888eb0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

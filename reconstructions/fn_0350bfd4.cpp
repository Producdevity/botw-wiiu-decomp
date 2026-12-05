#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1049011c, data_104940a0, data_102d36d0,
                            Token, data_10485ed4, data_10486d3c, data_102d36c0,
                            Token, data_10485ed0, data_10486d38, data_102d36b0);

extern "C" bool fn_0350bfd4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

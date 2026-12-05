#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10487a58, data_10487a5c, data_10026acc,
                            Token, data_10485ed4, data_10486d3c, data_10026a8c,
                            Token, data_10485ed0, data_10486d38, data_10026a7c);

extern "C" bool fn_0211d2d8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

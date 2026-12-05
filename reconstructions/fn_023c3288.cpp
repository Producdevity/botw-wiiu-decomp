#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048a6ec, data_1048a6f0, data_100a108c,
                            Token, data_10485ed4, data_10486d3c, data_100a106c,
                            Token, data_10485ed0, data_10486d38, data_100a105c);

extern "C" bool fn_023c3288(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

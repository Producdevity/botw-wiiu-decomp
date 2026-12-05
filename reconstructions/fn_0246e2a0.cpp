#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048b058, data_1048b05c, data_100be3a4,
                            Token, data_10485ed4, data_10486d3c, data_100be364,
                            Token, data_10485ed0, data_10486d38, data_100be354);

extern "C" bool fn_0246e2a0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

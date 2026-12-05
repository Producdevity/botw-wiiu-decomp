#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_104870e4, data_104870e0, data_10010908,
                            Token, data_10485ed4, data_10486d3c, data_100108f8,
                            Token, data_10485ed0, data_10486d38, data_100108e8);

extern "C" bool fn_02089a64(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

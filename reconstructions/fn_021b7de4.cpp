#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_104884a4, data_104884a8, data_10041500,
                            Token, data_10485ed4, data_10486d3c, data_100414f0,
                            Token, data_10485ed0, data_10486d38, data_100414e0);

extern "C" bool fn_021b7de4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

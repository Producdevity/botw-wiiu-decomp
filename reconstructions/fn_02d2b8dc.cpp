#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10490228, data_1049126c, data_101e12d8,
                            Token, data_10485ed8, data_10486e88, data_101e12c8,
                            Token, data_10485ed0, data_10486d38, data_101e12b8);

extern "C" bool fn_02d2b8dc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

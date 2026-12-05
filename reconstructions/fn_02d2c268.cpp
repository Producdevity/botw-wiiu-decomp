#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10490230, data_10491278, data_101e1ca4,
                            Token, data_10485ed8, data_10486e88, data_101e1c94,
                            Token, data_10485ed0, data_10486d38, data_101e1c84);

extern "C" bool fn_02d2c268(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

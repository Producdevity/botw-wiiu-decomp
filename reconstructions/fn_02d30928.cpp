#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10490238, data_10491280, data_101e2440,
                            Token, data_10485ed8, data_10486e88, data_101e2430,
                            Token, data_10485ed0, data_10486d38, data_101e23b8);

extern "C" bool fn_02d30928(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

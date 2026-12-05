#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10490234, data_1049127c, data_101e1e28,
                            Token, data_10485ed8, data_10486e88, data_101e1e18,
                            Token, data_10485ed0, data_10486d38, data_101e1e08);

extern "C" bool fn_02d2f7d8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

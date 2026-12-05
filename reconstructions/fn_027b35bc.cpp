#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048ce80, data_1048ce84, data_101300b0,
                            Token, data_10485ed8, data_10486e88, data_101300a0,
                            Token, data_10485ed0, data_10486d38, data_10130090);

extern "C" bool fn_027b35bc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

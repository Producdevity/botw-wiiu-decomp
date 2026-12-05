#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048ddb4, data_1048ddb8, data_101638e0,
                            Token, data_10485ed8, data_10486e88, data_101638d0,
                            Token, data_10485ed0, data_10486d38, data_101638c0);

extern "C" bool fn_029158bc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

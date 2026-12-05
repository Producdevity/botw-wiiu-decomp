#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048b4d0, data_1048b4d4, data_101647d8,
                            Token, data_10485ed8, data_10486e88, data_101647c8,
                            Token, data_10485ed0, data_10486d38, data_101647b8);

extern "C" bool fn_0291966c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

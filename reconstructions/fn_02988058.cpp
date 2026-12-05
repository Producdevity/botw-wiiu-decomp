#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048e30c, data_1048e308, data_10174508,
                            Token, data_10485ed8, data_10486e88, data_101744f8,
                            Token, data_10485ed0, data_10486d38, data_101744e8);

extern "C" bool fn_02988058(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

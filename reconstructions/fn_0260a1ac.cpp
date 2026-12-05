#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048bf44, data_1048bf48, data_100f5e40,
                            Token, data_10485ed8, data_10486e88, data_100f5e30,
                            Token, data_10485ed0, data_10486d38, data_100f5e20);

extern "C" bool fn_0260a1ac(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

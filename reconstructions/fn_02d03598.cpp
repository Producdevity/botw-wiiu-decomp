#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_104901f8, data_104911a0, data_101ded20,
                            Token, data_10485ed8, data_10486e88, data_101ded10,
                            Token, data_10485ed0, data_10486d38, data_101ded00);

extern "C" bool fn_02d03598(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

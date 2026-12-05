#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048cf24, data_1048cf20, data_10134100,
                            Token, data_10485ed8, data_10486e88, data_101340f0,
                            Token, data_10485ed0, data_10486d38, data_101340e0);

extern "C" bool fn_027da618(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

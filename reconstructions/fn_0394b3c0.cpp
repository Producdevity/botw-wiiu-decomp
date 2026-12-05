#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_104964a4, data_10496c48, data_1033fd38,
                            Token, data_1048f524, data_10492364, data_1033fd28,
                            Token, data_10485f10, data_10491608, data_1033fcf8);

extern "C" bool fn_0394b3c0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_104904a0, data_10495d44, data_10339700,
                            Token, data_10490494, data_10495d40, data_103396f0,
                            Token, data_10490490, data_104957dc, data_103396e0);

extern "C" bool fn_0392691c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

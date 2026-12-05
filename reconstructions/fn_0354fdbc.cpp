#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_104941c0, data_10494b18, data_102e088c,
                            Token, data_10486c80, data_104912b4, data_102e087c,
                            Token, data_10486c7c, data_104912b0, data_102e07f4);

extern "C" bool fn_0354fdbc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

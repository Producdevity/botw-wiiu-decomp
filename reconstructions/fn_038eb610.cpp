#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10494158, data_104968a8, data_10334c70,
                            Token, data_10486c80, data_104912b4, data_10334c60,
                            Token, data_10486c7c, data_104912b0, data_10334c40);

extern "C" bool fn_038eb610(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

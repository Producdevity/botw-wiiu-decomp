#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048e1e8, data_10494234, data_102dada0,
                            Token, data_10486c80, data_104912b4, data_102dad90,
                            Token, data_10486c7c, data_104912b0, data_102dad70);

extern "C" bool fn_035398c8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

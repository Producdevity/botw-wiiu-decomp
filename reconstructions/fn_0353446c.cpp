#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048e4ac, data_10494248, data_102d99fc,
                            Token, data_10486c80, data_104912b4, data_102d9984,
                            Token, data_10486c7c, data_104912b0, data_102d9964);

extern "C" bool fn_0353446c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

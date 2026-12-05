#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10488180, data_10488184, data_10038f6c,
                            Token, data_10485ed4, data_10486d3c, data_10038f4c,
                            Token, data_10485ed0, data_10486d38, data_10038f3c);

extern "C" bool fn_02185b24(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

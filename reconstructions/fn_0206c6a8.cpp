#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10486d98, data_10486d9c, data_1000b2ec,
                            Token, data_10485ed4, data_10486d3c, data_1000b2dc,
                            Token, data_10485ed0, data_10486d38, data_1000b2cc);

extern "C" bool fn_0206c6a8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

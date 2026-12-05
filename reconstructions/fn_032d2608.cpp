#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_104895a0, data_104895a4, data_102a92e8,
                            Token, data_10485ed4, data_10486d3c, data_102a92d8,
                            Token, data_10485ed0, data_10486d38, data_102a92c8);

extern "C" bool fn_032d2608(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

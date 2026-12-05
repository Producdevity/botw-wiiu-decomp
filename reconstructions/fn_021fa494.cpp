#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_104889e0, data_104889e4, data_1004fe28,
                            Token, data_10485ed4, data_10486d3c, data_1004fe18,
                            Token, data_10485ed0, data_10486d38, data_1004fe08);

extern "C" bool fn_021fa494(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10489450, data_10489454, data_1006ca58,
                            Token, data_10485ed4, data_10486d3c, data_1006ca48,
                            Token, data_10485ed0, data_10486d38, data_1006ca38);

extern "C" bool fn_02285e84(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

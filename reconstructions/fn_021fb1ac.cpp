#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_104889f0, data_104889f4, data_10050020,
                            Token, data_10485ed4, data_10486d3c, data_10050010,
                            Token, data_10485ed0, data_10486d38, data_10050000);

extern "C" bool fn_021fb1ac(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

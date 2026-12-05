#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10488b68, data_10488b6c, data_1005439c,
                            Token, data_10485ed4, data_10486d3c, data_1005438c,
                            Token, data_10485ed0, data_10486d38, data_1005437c);

extern "C" bool fn_0220d488(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

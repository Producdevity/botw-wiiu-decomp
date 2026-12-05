#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1049014c, data_10492600, data_10282c74,
                            Token, data_10485ed4, data_10486d3c, data_10282c64,
                            Token, data_10485ed0, data_10486d38, data_10282c54);

extern "C" bool fn_0311c4cc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

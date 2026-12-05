#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10488510, data_10488514, data_100426ac,
                            Token, data_10485ed4, data_10486d3c, data_1004269c,
                            Token, data_10485ed0, data_10486d38, data_1004268c);

extern "C" bool fn_021bd820(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

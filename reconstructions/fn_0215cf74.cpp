#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10487e98, data_10487e9c, data_10031174,
                            Token, data_10485ed4, data_10486d3c, data_10031164,
                            Token, data_10485ed0, data_10486d38, data_10031154);

extern "C" bool fn_0215cf74(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10487de0, data_10487de4, data_1002f44c,
                            Token, data_10485ed4, data_10486d3c, data_1002f43c,
                            Token, data_10485ed0, data_10486d38, data_1002f42c);

extern "C" bool fn_02153024(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10488d8c, data_10488d90, data_10058b1c,
                            Token, data_10485ed4, data_10486d3c, data_10058b0c,
                            Token, data_10485ed0, data_10486d38, data_10058afc);

extern "C" bool fn_0221d268(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

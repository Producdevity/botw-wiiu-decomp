#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048908c, data_10489088, data_10062ce0,
                            Token, data_10485ed4, data_10486d3c, data_10062cc0,
                            Token, data_10485ed0, data_10486d38, data_10062cb0);

extern "C" bool fn_022563f4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10488b14, data_10488b10, data_10053484,
                            Token, data_10485ed4, data_10486d3c, data_10053434,
                            Token, data_10485ed0, data_10486d38, data_10053424);

extern "C" bool fn_022090c8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

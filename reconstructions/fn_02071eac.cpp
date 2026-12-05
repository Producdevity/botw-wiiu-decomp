#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10486e68, data_10486e6c, data_1000c0b4,
                            Token, data_10485ed4, data_10486d3c, data_1000c0a4,
                            Token, data_10485ed0, data_10486d38, data_1000c094);

extern "C" bool fn_02071eac(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10487f20, data_10487f24, data_10032bf8,
                            Token, data_10485ed4, data_10486d3c, data_10032be8,
                            Token, data_10485ed0, data_10486d38, data_10032bd8);

extern "C" bool fn_021637a4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

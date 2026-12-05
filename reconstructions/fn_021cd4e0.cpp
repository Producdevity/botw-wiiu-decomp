#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_104880c0, data_104880c4, data_10045450,
                            Token, data_10485ed4, data_10486d3c, data_10045440,
                            Token, data_10485ed0, data_10486d38, data_10045430);

extern "C" bool fn_021cd4e0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

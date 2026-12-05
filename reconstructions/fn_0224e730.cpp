#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10486e9c, data_10486ea0, data_100612cc,
                            Token, data_10485ed4, data_10486d3c, data_100612bc,
                            Token, data_10485ed0, data_10486d38, data_100612ac);

extern "C" bool fn_0224e730(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10487f38, data_10487f3c, data_100a9644,
                            Token, data_10485ed4, data_10486d3c, data_100a960c,
                            Token, data_10485ed0, data_10486d38, data_100a95fc);

extern "C" bool fn_023fad74(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10491290, data_10493250, data_102b2f64,
                            Token, data_104868a8, data_1049029c, data_102b2f54,
                            Token, data_104868a4, data_10486b30, data_102b2f34);

extern "C" bool fn_0333afe0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

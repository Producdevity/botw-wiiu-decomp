#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048fe28, data_10492e3c, data_102b106c,
                            Token, data_10485ed4, data_10486d3c, data_102b105c,
                            Token, data_10485ed0, data_10486d38, data_102b104c);

extern "C" bool fn_033280f0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

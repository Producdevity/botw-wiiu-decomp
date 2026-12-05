#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_104882cc, data_104882d0, data_1003bdb0,
                            Token, data_10485ed4, data_10486d3c, data_1003bda0,
                            Token, data_10485ed0, data_10486d38, data_1003bd90);

extern "C" bool fn_02198d24(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

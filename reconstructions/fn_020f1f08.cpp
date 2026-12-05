#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10487734, data_10487738, data_1001e390,
                            Token, data_10485ed4, data_10486d3c, data_1001e2d8,
                            Token, data_10485ed0, data_10486d38, data_1001e2c8);

extern "C" bool fn_020f1f08(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

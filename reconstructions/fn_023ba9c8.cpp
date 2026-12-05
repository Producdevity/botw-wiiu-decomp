#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10488f70, data_10488f6c, data_1009fa1c,
                            Token, data_10485ed4, data_10486d3c, data_1009fa0c,
                            Token, data_10485ed0, data_10486d38, data_1009f9fc);

extern "C" bool fn_023ba9c8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

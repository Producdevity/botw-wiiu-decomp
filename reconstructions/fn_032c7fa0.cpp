#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10488110, data_10488114, data_102a7a2c,
                            Token, data_10485ed4, data_10486d3c, data_102a7a1c,
                            Token, data_10485ed0, data_10486d38, data_102a7a0c);

extern "C" bool fn_032c7fa0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

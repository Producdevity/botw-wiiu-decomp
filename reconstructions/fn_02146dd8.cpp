#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10487cd8, data_10487cdc, data_1002cb30,
                            Token, data_10485ed4, data_10486d3c, data_1002cb20,
                            Token, data_10485ed0, data_10486d38, data_1002cb10);

extern "C" bool fn_02146dd8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

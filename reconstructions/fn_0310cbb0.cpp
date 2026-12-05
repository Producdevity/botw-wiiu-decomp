#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10492540, data_10492544, data_1027f7c8,
                            Token, data_10485cd8, data_10485cdc, data_1027f7b8,
                            Token, data_10485cd0, data_10485cd4, data_1027f7a8);

extern "C" bool fn_0310cbb0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

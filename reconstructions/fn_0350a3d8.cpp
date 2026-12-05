#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10490100, data_10494090, data_102d321c,
                            Token, data_10485ed4, data_10486d3c, data_102d320c,
                            Token, data_10485ed0, data_10486d38, data_102d31fc);

extern "C" bool fn_0350a3d8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10489adc, data_10489ae0, data_1007d56c,
                            Token, data_10485ed4, data_10486d3c, data_1007d55c,
                            Token, data_10485ed0, data_10486d38, data_1007d54c);

extern "C" bool fn_022fd01c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

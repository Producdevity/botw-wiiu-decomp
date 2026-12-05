#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10489cd8, data_10489cdc, data_100829ac,
                            Token, data_10485ed4, data_10486d3c, data_1008299c,
                            Token, data_10485ed0, data_10486d38, data_1008298c);

extern "C" bool fn_023118b4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

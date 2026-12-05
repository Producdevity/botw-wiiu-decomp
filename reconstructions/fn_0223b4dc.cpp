#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10488f4c, data_10488f50, data_1005e9ec,
                            Token, data_10485ed4, data_10486d3c, data_1005e9dc,
                            Token, data_10485ed0, data_10486d38, data_1005e9cc);

extern "C" bool fn_0223b4dc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

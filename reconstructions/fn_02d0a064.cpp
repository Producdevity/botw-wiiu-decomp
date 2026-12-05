#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10490210, data_104911b8, data_101dfb3c,
                            Token, data_10485ed8, data_10486e88, data_101dfb2c,
                            Token, data_10485ed0, data_10486d38, data_101dfb1c);

extern "C" bool fn_02d0a064(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

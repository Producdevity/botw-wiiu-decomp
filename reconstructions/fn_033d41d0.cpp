#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10490b38, data_10490d14, data_102bcd98,
                            Token, data_10490b2c, data_10490b64, data_102bcd58,
                            Token, data_10489478, data_10490b60, data_102bcd48);

extern "C" bool fn_033d41d0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

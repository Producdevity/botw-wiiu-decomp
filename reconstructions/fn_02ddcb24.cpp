#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10490e54, data_10490e58, data_101ec9e8,
                            Token, data_10490e64, data_10490e68, data_101ec9c8,
                            Token, data_10490e5c, data_10490e60, data_101ec8e8);

extern "C" bool fn_02ddcb24(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

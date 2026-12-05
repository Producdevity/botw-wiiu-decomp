#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10490b44, data_10490b48, data_101ee7a4,
                            Token, data_10490b2c, data_10490b64, data_101ee764,
                            Token, data_10489478, data_10490b60, data_101ee754);

extern "C" bool fn_02de632c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10490b50, data_10490b4c, data_10213c88,
                            Token, data_10490b2c, data_10490b64, data_10213c48,
                            Token, data_10489478, data_10490b60, data_10213c38);

extern "C" bool fn_02e37bb0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

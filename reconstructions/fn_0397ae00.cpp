#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10490b68, data_10490b6c, data_103484d0,
                            Token, data_10490b2c, data_10490b64, data_10348490,
                            Token, data_10489478, data_10490b60, data_10348480);

extern "C" bool fn_0397ae00(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

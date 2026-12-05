#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10486d5c, data_10490d24, data_1028bf9c,
                            Token, data_10485d48, data_10490d34, data_1028bf8c,
                            Token, data_10485d44, data_10490d30, data_1028bf5c);

extern "C" bool fn_031903a8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_104863b0, data_10490d48, data_1025fd00,
                            Token, data_10486398, data_10490d44, data_1025fcf0,
                            Token, data_10486394, data_10490d40, data_1025fcc0);

extern "C" bool fn_0309d1c0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

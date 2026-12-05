#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048c5ec, data_1048c5f0, data_101108fc,
                            Token, data_10485ed8, data_10486e88, data_101108ec,
                            Token, data_10485ed0, data_10486d38, data_101108dc);

extern "C" bool fn_026c0e78(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

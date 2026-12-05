#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048dfa8, data_1048dfac, data_101695ec,
                            Token, data_10485ed8, data_10486e88, data_101695dc,
                            Token, data_10485ed0, data_10486d38, data_101695cc);

extern "C" bool fn_029320cc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

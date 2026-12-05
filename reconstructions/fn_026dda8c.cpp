#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048c750, data_1048c754, data_1011597c,
                            Token, data_10485ed8, data_10486e88, data_1011596c,
                            Token, data_10485ed0, data_10486d38, data_1011595c);

extern "C" bool fn_026dda8c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

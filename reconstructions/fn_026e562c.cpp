#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048c79c, data_1048c7a0, data_10116cf0,
                            Token, data_10485ed8, data_10486e88, data_10116ce0,
                            Token, data_10485ed0, data_10486d38, data_10116cd0);

extern "C" bool fn_026e562c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

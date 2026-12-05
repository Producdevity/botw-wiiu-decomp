#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048fd78, data_10492c80, data_102a5358,
                            Token, data_10485ed4, data_10486d3c, data_102a5348,
                            Token, data_10485ed0, data_10486d38, data_102a5338);

extern "C" bool fn_032b4b9c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

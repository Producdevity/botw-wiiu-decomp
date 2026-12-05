#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048c894, data_1048c898, data_1011bfd8,
                            Token, data_10485ed8, data_10486e88, data_1011bfc8,
                            Token, data_10485ed0, data_10486d38, data_1011bfb8);

extern "C" bool fn_02716c4c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048e1f4, data_1048e1f8, data_1016ffdc,
                            Token, data_10485ed8, data_10486e88, data_1016ffcc,
                            Token, data_10485ed0, data_10486d38, data_1016ffbc);

extern "C" bool fn_0296b0b4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

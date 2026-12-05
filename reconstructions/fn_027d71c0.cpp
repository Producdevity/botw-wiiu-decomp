#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048cf14, data_1048cf10, data_10133a74,
                            Token, data_10485ed8, data_10486e88, data_10133a64,
                            Token, data_10485ed0, data_10486d38, data_10133a54);

extern "C" bool fn_027d71c0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

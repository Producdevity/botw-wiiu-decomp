#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048d2b0, data_1048d2b4, data_1013b888,
                            Token, data_10485ed8, data_10486e88, data_1013b878,
                            Token, data_10485ed0, data_10486d38, data_1013b868);

extern "C" bool fn_0280c8bc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

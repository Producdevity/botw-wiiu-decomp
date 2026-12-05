#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048c274, data_1048c270, data_101028f8,
                            Token, data_10485ed8, data_10486e88, data_101028e8,
                            Token, data_10485ed0, data_10486d38, data_101028d8);

extern "C" bool fn_0265d020(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048d2a8, data_1048d2ac, data_1013b570,
                            Token, data_10485ed8, data_10486e88, data_1013b560,
                            Token, data_10485ed0, data_10486d38, data_1013b550);

extern "C" bool fn_0280c2a4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048ca7c, data_1048ca78, data_101202f0,
                            Token, data_10485ed8, data_10486e88, data_101202a8,
                            Token, data_10485ed0, data_10486d38, data_10120298);

extern "C" bool fn_0273457c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

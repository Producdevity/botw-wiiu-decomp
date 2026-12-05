#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048d0a0, data_1048d0a4, data_10138494,
                            Token, data_10485ed8, data_10486e88, data_10138484,
                            Token, data_10485ed0, data_10486d38, data_10138474);

extern "C" bool fn_027ee514(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

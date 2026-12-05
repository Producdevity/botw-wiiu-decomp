#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048e300, data_1048e304, data_1017430c,
                            Token, data_10485ed8, data_10486e88, data_101742fc,
                            Token, data_10485ed0, data_10486d38, data_101742ec);

extern "C" bool fn_02986bd8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

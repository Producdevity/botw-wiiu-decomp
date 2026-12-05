#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10490244, data_1049295c, data_1029d14c,
                            Token, data_10485ed8, data_10486e88, data_1029d13c,
                            Token, data_10485ed0, data_10486d38, data_1029d12c);

extern "C" bool fn_032763d8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

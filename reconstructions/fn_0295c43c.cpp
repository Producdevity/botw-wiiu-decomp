#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048e140, data_1048e144, data_1016dc2c,
                            Token, data_10485ed8, data_10486e88, data_1016dc1c,
                            Token, data_10485ed0, data_10486d38, data_1016dc0c);

extern "C" bool fn_0295c43c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

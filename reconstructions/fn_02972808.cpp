#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048e264, data_1048e268, data_10171690,
                            Token, data_10485ed8, data_10486e88, data_10171680,
                            Token, data_10485ed0, data_10486d38, data_10171670);

extern "C" bool fn_02972808(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

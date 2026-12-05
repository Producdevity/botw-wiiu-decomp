#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048be00, data_1048bdfc, data_100f0938,
                            Token, data_10485ed8, data_10486e88, data_100f0928,
                            Token, data_10485ed0, data_10486d38, data_100f0918);

extern "C" bool fn_025e26ec(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

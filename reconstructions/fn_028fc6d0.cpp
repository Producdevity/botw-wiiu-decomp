#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048dc7c, data_1048dc80, data_1015ea30,
                            Token, data_10485ed8, data_10486e88, data_1015ea20,
                            Token, data_10485ed0, data_10486d38, data_1015ea10);

extern "C" bool fn_028fc6d0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

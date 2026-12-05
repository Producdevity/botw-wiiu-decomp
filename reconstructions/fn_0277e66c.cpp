#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048cd8c, data_1048cd88, data_1012b2f0,
                            Token, data_10485ed8, data_10486e88, data_1012b2e0,
                            Token, data_10485ed0, data_10486d38, data_1012b2d0);

extern "C" bool fn_0277e66c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

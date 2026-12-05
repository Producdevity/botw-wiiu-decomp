#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048d77c, data_1048d778, data_101495ec,
                            Token, data_10485ed8, data_10486e88, data_101495dc,
                            Token, data_10485ed0, data_10486d38, data_101495cc);

extern "C" bool fn_0286a5c8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

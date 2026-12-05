#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048d748, data_1048d74c, data_101482a0,
                            Token, data_10485ed8, data_10486e88, data_10148290,
                            Token, data_10485ed0, data_10486d38, data_10148280);

extern "C" bool fn_0285de18(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

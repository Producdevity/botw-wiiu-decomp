#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048bc58, data_1048bc5c, data_100e8f1c,
                            Token, data_10485ed8, data_10486e88, data_100e8f0c,
                            Token, data_10485ed0, data_10486d38, data_100e8efc);

extern "C" bool fn_0259cfc4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

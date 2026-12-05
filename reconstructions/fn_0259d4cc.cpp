#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048bc60, data_1048bc64, data_100e908c,
                            Token, data_10485ed8, data_10486e88, data_100e907c,
                            Token, data_10485ed0, data_10486d38, data_100e906c);

extern "C" bool fn_0259d4cc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

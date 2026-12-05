#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048cb84, data_1048cb80, data_1012470c,
                            Token, data_10485ed8, data_10486e88, data_101246fc,
                            Token, data_10485ed0, data_10486d38, data_101246ec);

extern "C" bool fn_02755b50(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

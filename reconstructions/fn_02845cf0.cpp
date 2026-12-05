#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048d5e0, data_1048d5e4, data_10143f60,
                            Token, data_10485ed8, data_10486e88, data_10143f50,
                            Token, data_10485ed0, data_10486d38, data_10143f40);

extern "C" bool fn_02845cf0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

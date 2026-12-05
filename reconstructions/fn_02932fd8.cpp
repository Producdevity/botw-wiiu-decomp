#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048dfb8, data_1048dfbc, data_1016993c,
                            Token, data_10485ed8, data_10486e88, data_1016992c,
                            Token, data_10485ed0, data_10486d38, data_1016991c);

extern "C" bool fn_02932fd8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

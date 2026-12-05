#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048fdcc, data_10492cdc, data_102a7d48,
                            Token, data_10485ed4, data_10486d3c, data_102a7d38,
                            Token, data_10485ed0, data_10486d38, data_102a7d28);

extern "C" bool fn_032c89ac(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

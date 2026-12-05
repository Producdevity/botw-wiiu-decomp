#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_104900e4, data_10492d1c, data_102a9bfc,
                            Token, data_10485ed4, data_10486d3c, data_102a9bec,
                            Token, data_10485ed0, data_10486d38, data_102a9bdc);

extern "C" bool fn_032d6670(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

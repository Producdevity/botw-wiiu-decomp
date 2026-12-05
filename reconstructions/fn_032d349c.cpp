#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048fdf8, data_10492d0c, data_102a945c,
                            Token, data_10485ed4, data_10486d3c, data_102a944c,
                            Token, data_10485ed0, data_10486d38, data_102a943c);

extern "C" bool fn_032d349c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

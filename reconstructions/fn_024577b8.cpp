#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048af00, data_1048aefc, data_100ba138,
                            Token, data_10485ed4, data_10486d3c, data_100ba128,
                            Token, data_10485ed0, data_10486d38, data_100ba118);

extern "C" bool fn_024577b8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

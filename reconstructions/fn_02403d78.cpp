#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048a9dc, data_1048a9d8, data_100aac98,
                            Token, data_10485ed4, data_10486d3c, data_100aac88,
                            Token, data_10485ed0, data_10486d38, data_100aac78);

extern "C" bool fn_02403d78(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

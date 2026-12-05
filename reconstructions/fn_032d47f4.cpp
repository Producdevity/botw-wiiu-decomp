#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_104874d8, data_104874dc, data_102a95f8,
                            Token, data_10485ed4, data_10486d3c, data_102a95e8,
                            Token, data_10485ed0, data_10486d38, data_102a95d8);

extern "C" bool fn_032d47f4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

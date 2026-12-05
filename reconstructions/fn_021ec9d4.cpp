#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_104888b4, data_104888b8, data_1004d4a8,
                            Token, data_10485ed4, data_10486d3c, data_1004d498,
                            Token, data_10485ed0, data_10486d38, data_1004d488);

extern "C" bool fn_021ec9d4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

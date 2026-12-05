#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10487e00, data_10487e04, data_1002f9d8,
                            Token, data_10485ed4, data_10486d3c, data_1002f9c8,
                            Token, data_10485ed0, data_10486d38, data_1002f9b8);

extern "C" bool fn_02154fec(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

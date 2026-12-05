#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048a4f4, data_1048a4f8, data_1009b5b8,
                            Token, data_10485ed4, data_10486d3c, data_1009b5a8,
                            Token, data_10485ed0, data_10486d38, data_1009b598);

extern "C" bool fn_023a6704(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

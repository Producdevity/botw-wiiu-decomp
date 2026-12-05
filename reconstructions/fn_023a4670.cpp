#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048a4d4, data_1048a4d8, data_1009ae24,
                            Token, data_10485ed4, data_10486d3c, data_1009ae14,
                            Token, data_10485ed0, data_10486d38, data_1009ae04);

extern "C" bool fn_023a4670(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

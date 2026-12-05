#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048a4ac, data_1048a4b0, data_1009a6ac,
                            Token, data_10485ed4, data_10486d3c, data_1009a69c,
                            Token, data_10485ed0, data_10486d38, data_1009a68c);

extern "C" bool fn_023a2558(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

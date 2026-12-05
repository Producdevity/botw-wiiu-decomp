#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048a160, data_1048a164, data_10090330,
                            Token, data_10485ed4, data_10486d3c, data_10090320,
                            Token, data_10485ed0, data_10486d38, data_10090310);

extern "C" bool fn_023669d8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

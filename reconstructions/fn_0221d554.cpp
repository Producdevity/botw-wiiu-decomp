#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10488d94, data_10488d98, data_10058c64,
                            Token, data_10485ed4, data_10486d3c, data_10058c54,
                            Token, data_10485ed0, data_10486d38, data_10058c44);

extern "C" bool fn_0221d554(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

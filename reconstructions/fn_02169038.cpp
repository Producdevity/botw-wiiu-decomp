#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10487f88, data_10487f84, data_10033a60,
                            Token, data_10485ed4, data_10486d3c, data_10033a50,
                            Token, data_10485ed0, data_10486d38, data_10033a40);

extern "C" bool fn_02169038(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

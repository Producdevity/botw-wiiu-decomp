#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048838c, data_10488390, data_1003e0ec,
                            Token, data_10485ed4, data_10486d3c, data_1003e0dc,
                            Token, data_10485ed0, data_10486d38, data_1003e0cc);

extern "C" bool fn_021a5038(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

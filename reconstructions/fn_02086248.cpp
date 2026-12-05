#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10487070, data_10487074, data_1000f930,
                            Token, data_10485ed4, data_10486d3c, data_1000f8d0,
                            Token, data_10485ed0, data_10486d38, data_1000f8c0);

extern "C" bool fn_02086248(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

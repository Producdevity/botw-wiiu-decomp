#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10489de0, data_10489de4, data_10085720,
                            Token, data_10485ed4, data_10486d3c, data_10085710,
                            Token, data_10485ed0, data_10486d38, data_10085700);

extern "C" bool fn_0231f900(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10489dc0, data_10489dc4, data_102b1374,
                            Token, data_10485ed4, data_10486d3c, data_102b1364,
                            Token, data_10485ed0, data_10486d38, data_102b1354);

extern "C" bool fn_033291b0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

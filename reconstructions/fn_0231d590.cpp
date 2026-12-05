#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10489db0, data_10489db4, data_10084fdc,
                            Token, data_10485ed4, data_10486d3c, data_10084fcc,
                            Token, data_10485ed0, data_10486d38, data_10084fbc);

extern "C" bool fn_0231d590(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

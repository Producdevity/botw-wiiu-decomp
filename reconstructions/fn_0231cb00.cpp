#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10489da0, data_10489da4, data_10084d58,
                            Token, data_10485ed4, data_10486d3c, data_10084d48,
                            Token, data_10485ed0, data_10486d38, data_10084d38);

extern "C" bool fn_0231cb00(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

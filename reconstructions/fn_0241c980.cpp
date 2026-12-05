#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10489c30, data_10489c34, data_100af60c,
                            Token, data_10485ed4, data_10486d3c, data_100af5fc,
                            Token, data_10485ed0, data_10486d38, data_100af5ec);

extern "C" bool fn_0241c980(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

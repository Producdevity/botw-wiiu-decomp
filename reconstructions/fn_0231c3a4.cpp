#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10489d90, data_10489d94, data_10084ab0,
                            Token, data_10485ed4, data_10486d3c, data_10084aa0,
                            Token, data_10485ed0, data_10486d38, data_10084a90);

extern "C" bool fn_0231c3a4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

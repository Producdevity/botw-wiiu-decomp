#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10489a50, data_10489a54, data_1007bfa0,
                            Token, data_10485ed4, data_10486d3c, data_1007bf90,
                            Token, data_10485ed0, data_10486d38, data_1007bf80);

extern "C" bool fn_022f59e8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

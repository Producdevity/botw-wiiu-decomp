#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10486d80, data_10486d84, data_1001e568,
                            Token, data_10485ed4, data_10486d3c, data_1001e558,
                            Token, data_10485ed0, data_10486d38, data_1001e548);

extern "C" bool fn_020f24a8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048e394, data_1048e390, data_10176c6c,
                            Token, data_10485ed8, data_10486e88, data_10176c5c,
                            Token, data_10485ed0, data_10486d38, data_10176c4c);

extern "C" bool fn_0299fc00(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

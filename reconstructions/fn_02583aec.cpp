#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048bb38, data_1048bb3c, data_100e50d8,
                            Token, data_10485ed8, data_10486e88, data_100e50c8,
                            Token, data_10485ed0, data_10486d38, data_100e50b8);

extern "C" bool fn_02583aec(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

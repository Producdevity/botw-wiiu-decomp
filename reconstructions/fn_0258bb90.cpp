#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048bbc4, data_1048bbc0, data_100e6aac,
                            Token, data_10485ed8, data_10486e88, data_100e6a9c,
                            Token, data_10485ed0, data_10486d38, data_100e6a8c);

extern "C" bool fn_0258bb90(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

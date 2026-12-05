#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048cc28, data_1048cc2c, data_10126dc0,
                            Token, data_10485ed8, data_10486e88, data_10126db0,
                            Token, data_10485ed0, data_10486d38, data_10126da0);

extern "C" bool fn_027614b8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

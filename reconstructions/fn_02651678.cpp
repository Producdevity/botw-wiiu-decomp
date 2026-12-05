#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048c1cc, data_1048c1d0, data_10100490,
                            Token, data_10485ed8, data_10486e88, data_10100480,
                            Token, data_10485ed0, data_10486d38, data_10100470);

extern "C" bool fn_02651678(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

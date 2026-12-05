#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048701c, data_10487020, data_1000ee38,
                            Token, data_10485ed4, data_10486d3c, data_1000ee28,
                            Token, data_10485ed0, data_10486d38, data_1000ee18);

extern "C" bool fn_02080f28(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

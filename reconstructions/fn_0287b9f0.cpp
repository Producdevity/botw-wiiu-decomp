#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048d814, data_1048d810, data_1014c168,
                            Token, data_10485ed8, data_10486e88, data_1014c158,
                            Token, data_10485ed0, data_10486d38, data_1014c148);

extern "C" bool fn_0287b9f0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

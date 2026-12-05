#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048ca3c, data_1048ca38, data_1011f3ac,
                            Token, data_10485ed8, data_10486e88, data_1011f39c,
                            Token, data_10485ed0, data_10486d38, data_1011f38c);

extern "C" bool fn_0272e630(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

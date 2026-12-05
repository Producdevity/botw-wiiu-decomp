#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048cf8c, data_1048cf90, data_10135b2c,
                            Token, data_10485ed8, data_10486e88, data_10135b1c,
                            Token, data_10485ed0, data_10486d38, data_10135b0c);

extern "C" bool fn_027e3f30(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

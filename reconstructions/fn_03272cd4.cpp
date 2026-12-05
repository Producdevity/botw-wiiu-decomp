#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1049019c, data_10492954, data_1029c9ac,
                            Token, data_10485ed8, data_10486e88, data_1029c99c,
                            Token, data_10485ed0, data_10486d38, data_1029c98c);

extern "C" bool fn_03272cd4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

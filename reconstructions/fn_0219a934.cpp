#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_104882e4, data_104882e8, data_1003c1bc,
                            Token, data_10485ed4, data_10486d3c, data_1003c1ac,
                            Token, data_10485ed0, data_10486d38, data_1003c19c);

extern "C" bool fn_0219a934(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

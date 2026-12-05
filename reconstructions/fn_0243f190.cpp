#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048ad94, data_1048ad98, data_100b5654,
                            Token, data_10485ed4, data_10486d3c, data_100b55dc,
                            Token, data_10485ed0, data_10486d38, data_100b55cc);

extern "C" bool fn_0243f190(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

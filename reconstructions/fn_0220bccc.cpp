#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10488b3c, data_10488b38, data_100539d0,
                            Token, data_10485ed4, data_10486d3c, data_10053880,
                            Token, data_10485ed0, data_10486d38, data_10053870);

extern "C" bool fn_0220bccc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

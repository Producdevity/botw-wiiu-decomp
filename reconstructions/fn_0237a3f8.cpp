#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048a258, data_1048a25c, data_10093268,
                            Token, data_10485ed4, data_10486d3c, data_10093258,
                            Token, data_10485ed0, data_10486d38, data_10093248);

extern "C" bool fn_0237a3f8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

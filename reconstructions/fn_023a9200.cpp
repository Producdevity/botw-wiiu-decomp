#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048a54c, data_1048a550, data_1009c264,
                            Token, data_10485ed4, data_10486d3c, data_1009c254,
                            Token, data_10485ed0, data_10486d38, data_1009c244);

extern "C" bool fn_023a9200(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

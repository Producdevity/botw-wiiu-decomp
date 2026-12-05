#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10489928, data_10489924, data_1007871c,
                            Token, data_10485ed4, data_10486d3c, data_1007870c,
                            Token, data_10485ed0, data_10486d38, data_100786fc);

extern "C" bool fn_022df110(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10489a30, data_10489a34, data_1007b98c,
                            Token, data_10485ed4, data_10486d3c, data_1007b97c,
                            Token, data_10485ed0, data_10486d38, data_1007b96c);

extern "C" bool fn_022f2d74(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

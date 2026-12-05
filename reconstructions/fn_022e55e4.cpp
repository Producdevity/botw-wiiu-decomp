#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048994c, data_10489950, data_10079874,
                            Token, data_10485ed4, data_10486d3c, data_10079864,
                            Token, data_10485ed0, data_10486d38, data_10079854);

extern "C" bool fn_022e55e4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

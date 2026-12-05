#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048fe14, data_10494058, data_102d227c,
                            Token, data_10485ed4, data_10486d3c, data_102d226c,
                            Token, data_10485ed0, data_10486d38, data_102d225c);

extern "C" bool fn_03504764(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

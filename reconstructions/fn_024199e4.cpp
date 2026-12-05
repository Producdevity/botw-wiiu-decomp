#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048ab3c, data_1048ab40, data_100aed24,
                            Token, data_10485ed4, data_10486d3c, data_100aed14,
                            Token, data_10485ed0, data_10486d38, data_100aed04);

extern "C" bool fn_024199e4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

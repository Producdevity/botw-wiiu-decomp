#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048900c, data_10489010, data_100aee5c,
                            Token, data_10485ed4, data_10486d3c, data_100aee4c,
                            Token, data_10485ed0, data_10486d38, data_100aee3c);

extern "C" bool fn_0241a564(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

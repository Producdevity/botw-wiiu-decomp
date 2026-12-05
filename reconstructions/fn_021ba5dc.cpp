#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_104884d8, data_104884dc, data_10041bac,
                            Token, data_10485ed4, data_10486d3c, data_10041b9c,
                            Token, data_10485ed0, data_10486d38, data_10041b8c);

extern "C" bool fn_021ba5dc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

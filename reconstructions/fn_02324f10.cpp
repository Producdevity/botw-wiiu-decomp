#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10489e1c, data_10489e18, data_100860fc,
                            Token, data_10485ed4, data_10486d3c, data_100860ec,
                            Token, data_10485ed0, data_10486d38, data_100860dc);

extern "C" bool fn_02324f10(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

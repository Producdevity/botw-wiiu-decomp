#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048dd70, data_1048dd6c, data_10162920,
                            Token, data_10485ed8, data_10486e88, data_10162910,
                            Token, data_10485ed0, data_10486d38, data_10162900);

extern "C" bool fn_029127bc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

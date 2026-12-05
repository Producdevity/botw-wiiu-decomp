#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10493ffc, data_10494240, data_102d80a8,
                            Token, data_1048b760, data_104912bc, data_102d8098,
                            Token, data_1048b75c, data_104912b8, data_102d8078);

extern "C" bool fn_0352992c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

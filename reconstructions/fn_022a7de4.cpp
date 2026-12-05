#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10489668, data_1048966c, data_10071a84,
                            Token, data_10485ed4, data_10486d3c, data_10071a74,
                            Token, data_10485ed0, data_10486d38, data_10071a64);

extern "C" bool fn_022a7de4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

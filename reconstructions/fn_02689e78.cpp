#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048c4a0, data_1048c49c, data_101097a8,
                            Token, data_10485ed8, data_10486e88, data_10109770,
                            Token, data_10485ed0, data_10486d38, data_10109760);

extern "C" bool fn_02689e78(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

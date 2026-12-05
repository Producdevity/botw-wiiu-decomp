#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048dfc8, data_1048dfcc, data_10169d04,
                            Token, data_10485ed8, data_10486e88, data_10169cf4,
                            Token, data_10485ed0, data_10486d38, data_10169ce4);

extern "C" bool fn_029344c0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048dccc, data_1048dcd0, data_1015fe78,
                            Token, data_10485ed8, data_10486e88, data_1015fe68,
                            Token, data_10485ed0, data_10486d38, data_1015fe58);

extern "C" bool fn_029036dc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

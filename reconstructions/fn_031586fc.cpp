#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10490194, data_1049266c, data_102873ec,
                            Token, data_10485ed8, data_10486e88, data_102873dc,
                            Token, data_10485ed0, data_10486d38, data_102873cc);

extern "C" bool fn_031586fc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

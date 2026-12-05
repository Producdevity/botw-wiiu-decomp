#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048a604, data_1048a608, data_1009e2ec,
                            Token, data_10485ed4, data_10486d3c, data_1009e2dc,
                            Token, data_10485ed0, data_10486d38, data_1009e2cc);

extern "C" bool fn_023b45a4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

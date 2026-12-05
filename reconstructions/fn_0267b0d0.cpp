#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048c358, data_1048c354, data_101071fc,
                            Token, data_10485ed8, data_10486e88, data_101071ec,
                            Token, data_10485ed0, data_10486d38, data_101071dc);

extern "C" bool fn_0267b0d0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048e29c, data_1048e2a0, data_1017223c,
                            Token, data_10485ed8, data_10486e88, data_1017222c,
                            Token, data_10485ed0, data_10486d38, data_1017221c);

extern "C" bool fn_02975440(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

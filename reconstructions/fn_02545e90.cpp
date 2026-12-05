#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048b848, data_1048b84c, data_100db3ac,
                            Token, data_10485ed8, data_10486e88, data_100db39c,
                            Token, data_10485ed0, data_10486d38, data_100db38c);

extern "C" bool fn_02545e90(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

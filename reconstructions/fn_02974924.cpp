#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048e28c, data_1048e290, data_10171f08,
                            Token, data_10485ed8, data_10486e88, data_10171ef8,
                            Token, data_10485ed0, data_10486d38, data_10171ee8);

extern "C" bool fn_02974924(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

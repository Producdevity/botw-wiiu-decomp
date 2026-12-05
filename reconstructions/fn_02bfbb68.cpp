#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10490168, data_10490640, data_101bd6c4,
                            Token, data_10485ed8, data_10486e88, data_101bd6b4,
                            Token, data_10485ed0, data_10486d38, data_101bd6a4);

extern "C" bool fn_02bfbb68(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

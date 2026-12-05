#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_104901bc, data_10492d24, data_102a9f18,
                            Token, data_10485ed8, data_10486e88, data_102a9f08,
                            Token, data_10485ed0, data_10486d38, data_102a9ef8);

extern "C" bool fn_032d7fcc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

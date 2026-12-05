#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048d864, data_1048d860, data_1014d7a4,
                            Token, data_10485ed8, data_10486e88, data_1014d794,
                            Token, data_10485ed0, data_10486d38, data_1014d784);

extern "C" bool fn_02887898(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

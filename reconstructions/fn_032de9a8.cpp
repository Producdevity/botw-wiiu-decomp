#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10490258, data_10492d94, data_102aae54,
                            Token, data_10485ed8, data_10486e88, data_102aae44,
                            Token, data_10485ed0, data_10486d38, data_102aae34);

extern "C" bool fn_032de9a8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

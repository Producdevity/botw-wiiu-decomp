#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048c5f8, data_1048c5f4, data_10110ac4,
                            Token, data_10485ed8, data_10486e88, data_10110ab4,
                            Token, data_10485ed0, data_10486d38, data_10110aa4);

extern "C" bool fn_026c21f4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048c088, data_1048c084, data_100faae4,
                            Token, data_10485ed8, data_10486e88, data_100faad4,
                            Token, data_10485ed0, data_10486d38, data_100faac4);

extern "C" bool fn_0262ab04(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048c6f4, data_1048c6f8, data_10114234,
                            Token, data_10485ed8, data_10486e88, data_101141fc,
                            Token, data_10485ed0, data_10486d38, data_101141ec);

extern "C" bool fn_026d5a1c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

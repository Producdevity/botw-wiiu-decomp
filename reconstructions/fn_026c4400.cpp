#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048c614, data_1048c618, data_101112ac,
                            Token, data_10485ed8, data_10486e88, data_1011129c,
                            Token, data_10485ed0, data_10486d38, data_1011128c);

extern "C" bool fn_026c4400(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

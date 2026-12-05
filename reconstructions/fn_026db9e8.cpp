#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048c740, data_1048c744, data_1011519c,
                            Token, data_10485ed8, data_10486e88, data_1011518c,
                            Token, data_10485ed0, data_10486d38, data_1011517c);

extern "C" bool fn_026db9e8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

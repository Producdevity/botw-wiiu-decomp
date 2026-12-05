#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048a3c4, data_1048a3c8, data_10097894,
                            Token, data_10485ed4, data_10486d3c, data_10097884,
                            Token, data_10485ed0, data_10486d38, data_10097874);

extern "C" bool fn_023946c4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

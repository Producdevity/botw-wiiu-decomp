#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10489e84, data_10496c0c, data_1033a0e4,
                            Token, data_10489e78, data_10495dc0, data_1033a0d4,
                            Token, data_10489e74, data_10495dbc, data_1033a0b4);

extern "C" bool fn_0392d974(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

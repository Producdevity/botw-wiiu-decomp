#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10489e8c, data_10496664, data_1033a0f4,
                            Token, data_10489e88, data_10496660, data_1033a0d4,
                            Token, data_10489e74, data_10495dbc, data_1033a0b4);

extern "C" bool fn_0392db50(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_104865fc, data_1049184c, data_10218f54,
                            Token, data_104865ec, data_10491820, data_10218f44,
                            Token, data_104865e8, data_10491854, data_10218dbc);

extern "C" bool fn_02eacbf8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

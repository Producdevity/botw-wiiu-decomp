#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1049414c, data_104942a8, data_102d591c,
                            Token, data_10486c80, data_104912b4, data_102d590c,
                            Token, data_10486c7c, data_104912b0, data_102d58ec);

extern "C" bool fn_0351b384(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

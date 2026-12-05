#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10486de8, data_104871e0, data_10012f7c,
                            Token, data_10485e9c, data_10486518, data_10012ec4,
                            Token, data_10485e98, data_1048652c, data_10012dcc);

extern "C" bool fn_020aebc0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

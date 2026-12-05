#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048e3d0, data_1048e3d4, data_1017811c,
                            Token, data_10485ed8, data_10486e88, data_1017810c,
                            Token, data_10485ed0, data_10486d38, data_101780fc);

extern "C" bool fn_029ac058(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10488c68, data_10488c6c, data_100565ec,
                            Token, data_10485ed4, data_10486d3c, data_100565dc,
                            Token, data_10485ed0, data_10486d38, data_100565cc);

extern "C" bool fn_022152fc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

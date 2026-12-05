#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10489868, data_1048986c, data_10075fc4,
                            Token, data_10485ed4, data_10486d3c, data_10075fb4,
                            Token, data_10485ed0, data_10486d38, data_10075fa4);

extern "C" bool fn_022c8ae8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

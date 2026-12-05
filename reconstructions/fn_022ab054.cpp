#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10489688, data_1048968c, data_10072160,
                            Token, data_10485ed4, data_10486d3c, data_10072150,
                            Token, data_10485ed0, data_10486d38, data_10072140);

extern "C" bool fn_022ab054(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

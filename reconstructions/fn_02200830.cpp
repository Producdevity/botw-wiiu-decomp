#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_104888cc, data_104888d0, data_100516b8,
                            Token, data_10485ed4, data_10486d3c, data_10051698,
                            Token, data_10485ed0, data_10486d38, data_10051688);

extern "C" bool fn_02200830(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

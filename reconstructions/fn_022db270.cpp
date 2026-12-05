#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_104898fc, data_10489900, data_10078048,
                            Token, data_10485ed4, data_10486d3c, data_10078038,
                            Token, data_10485ed0, data_10486d38, data_10078028);

extern "C" bool fn_022db270(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

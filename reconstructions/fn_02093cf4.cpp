#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_104871c8, data_104871cc, data_10012844,
                            Token, data_10485ed4, data_10486d3c, data_10012834,
                            Token, data_10485ed0, data_10486d38, data_10012824);

extern "C" bool fn_02093cf4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

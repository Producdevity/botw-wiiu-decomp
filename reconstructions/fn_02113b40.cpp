#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_104879a0, data_104879a4, data_10024cd0,
                            Token, data_10485ed4, data_10486d3c, data_10024cc0,
                            Token, data_10485ed0, data_10486d38, data_10024cb0);

extern "C" bool fn_02113b40(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

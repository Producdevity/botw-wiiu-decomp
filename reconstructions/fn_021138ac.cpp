#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10487998, data_1048799c, data_10024b98,
                            Token, data_10485ed4, data_10486d3c, data_10024b88,
                            Token, data_10485ed0, data_10486d38, data_10024b78);

extern "C" bool fn_021138ac(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

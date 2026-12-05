#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048f544, data_10490d1c, data_1031d0bc,
                            Token, data_10486208, data_10490b24, data_1031d0ac,
                            Token, data_104861f8, data_10490b20, data_1031d09c);

extern "C" bool fn_037d3b0c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

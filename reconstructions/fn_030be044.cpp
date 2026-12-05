#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10486210, data_1049236c, data_1027aeec,
                            Token, data_10486208, data_10490b24, data_1027aedc,
                            Token, data_104861f8, data_10490b20, data_1027aecc);

extern "C" bool fn_030be044(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

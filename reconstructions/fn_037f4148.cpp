#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048680c, data_10493bdc, data_1031f74c,
                            Token, data_10486208, data_10490b24, data_1031f554,
                            Token, data_104861f8, data_10490b20, data_1031f524);

extern "C" bool fn_037f4148(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

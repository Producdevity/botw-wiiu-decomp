#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048c364, data_104912ac, data_102d7adc,
                            Token, data_1048b760, data_104912bc, data_102d7acc,
                            Token, data_1048b75c, data_104912b8, data_102d7aac);

extern "C" bool fn_03528bf4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048f110, data_104941d8, data_102d8e34,
                            Token, data_10486c80, data_104912b4, data_102d8e24,
                            Token, data_10486c7c, data_104912b0, data_102d8e04);

extern "C" bool fn_0352f8b0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

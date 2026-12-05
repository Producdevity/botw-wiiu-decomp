#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048e448, data_104940f0, data_102d4648,
                            Token, data_10486c80, data_104912b4, data_102d4638,
                            Token, data_10486c7c, data_104912b0, data_102d4618);

extern "C" bool fn_03510984(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

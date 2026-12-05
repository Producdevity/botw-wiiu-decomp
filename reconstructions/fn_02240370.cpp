#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10488f94, data_10488f90, data_1005f794,
                            Token, data_10485ed4, data_10486d3c, data_1005f784,
                            Token, data_10485ed0, data_10486d38, data_1005f774);

extern "C" bool fn_02240370(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

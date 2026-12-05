#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048d5dc, data_1048d5d8, data_10143d9c,
                            Token, data_10485ed8, data_10486e88, data_10143d8c,
                            Token, data_10485ed0, data_10486d38, data_10143d7c);

extern "C" bool fn_028447f4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10487770, data_10487774, data_100b5fe0,
                            Token, data_10487754, data_10487778, data_100b5fd0,
                            Token, data_10486f5c, data_104871b4, data_100b5f98);

extern "C" bool fn_02441e04(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

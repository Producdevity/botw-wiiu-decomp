#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048ae04, data_1048ae08, data_100b7308,
                            Token, data_10485ed4, data_10486d3c, data_100b72f8,
                            Token, data_10485ed0, data_10486d38, data_100b72e8);

extern "C" bool fn_02448678(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

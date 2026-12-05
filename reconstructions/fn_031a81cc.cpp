#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10486418, data_1048b628, data_1028d4a0,
                            Token, data_10486218, data_1048b624, data_1028d490,
                            Token, data_10486204, data_1048b620, data_1028d480);

extern "C" bool fn_031a81cc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

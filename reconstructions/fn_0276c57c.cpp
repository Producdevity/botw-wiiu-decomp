#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048ccc8, data_1048ccc4, data_10129288,
                            Token, data_10485ed8, data_10486e88, data_10129250,
                            Token, data_10485ed0, data_10486d38, data_10129240);

extern "C" bool fn_0276c57c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

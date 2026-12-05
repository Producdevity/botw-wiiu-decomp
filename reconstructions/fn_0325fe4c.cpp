#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048fbc0, data_104928f8, data_10299690,
                            Token, data_10485ed4, data_10486d3c, data_10299670,
                            Token, data_10485ed0, data_10486d38, data_10299660);

extern "C" bool fn_0325fe4c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

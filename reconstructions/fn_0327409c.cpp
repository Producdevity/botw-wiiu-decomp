#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_104901dc, data_10492958, data_1029cd6c,
                            Token, data_10485ed8, data_10486e88, data_1029cd5c,
                            Token, data_10485ed0, data_10486d38, data_1029cd4c);

extern "C" bool fn_0327409c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

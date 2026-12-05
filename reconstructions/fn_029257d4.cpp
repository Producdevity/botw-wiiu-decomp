#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048dedc, data_1048dee0, data_10166f3c,
                            Token, data_10485ed8, data_10486e88, data_10166f2c,
                            Token, data_10485ed0, data_10486d38, data_10166f1c);

extern "C" bool fn_029257d4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

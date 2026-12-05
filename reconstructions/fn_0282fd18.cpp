#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048d44c, data_1048d448, data_101407c0,
                            Token, data_10485ed8, data_10486e88, data_10140748,
                            Token, data_10485ed0, data_10486d38, data_10140738);

extern "C" bool fn_0282fd18(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

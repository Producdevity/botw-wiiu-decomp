#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_104899c4, data_104899c8, data_1007a770,
                            Token, data_10485ed4, data_10486d3c, data_1007a760,
                            Token, data_10485ed0, data_10486d38, data_1007a750);

extern "C" bool fn_022e9874(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

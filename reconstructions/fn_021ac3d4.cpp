#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_104883ec, data_104883f0, data_1003f314,
                            Token, data_10485ed4, data_10486d3c, data_1003f304,
                            Token, data_10485ed0, data_10486d38, data_1003f2f4);

extern "C" bool fn_021ac3d4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

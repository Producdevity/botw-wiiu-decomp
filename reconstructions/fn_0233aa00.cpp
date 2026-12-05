#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10489ec8, data_10489ec4, data_100881e4,
                            Token, data_10485ed4, data_10486d3c, data_100881d4,
                            Token, data_10485ed0, data_10486d38, data_100881c4);

extern "C" bool fn_0233aa00(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

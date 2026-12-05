#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_104928ec, data_10495c2c, data_102fcd14,
                            Token, data_10486540, data_10492318, data_102fcd04,
                            Token, data_10485d40, data_10492348, data_102fcce4);

extern "C" bool fn_03624a88(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

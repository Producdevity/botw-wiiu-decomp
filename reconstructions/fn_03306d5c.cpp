#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10486ab4, data_10492e20, data_102ad764,
                            Token, data_104868d0, data_104868cc, data_102ad754,
                            Token, data_104862fc, data_104868c8, data_102ad744);

extern "C" bool fn_03306d5c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

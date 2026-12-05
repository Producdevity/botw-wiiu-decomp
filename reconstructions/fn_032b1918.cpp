#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048fd64, data_10492c6c, data_102a4b50,
                            Token, data_10485ed4, data_10486d3c, data_102a4b40,
                            Token, data_10485ed0, data_10486d38, data_102a4b30);

extern "C" bool fn_032b1918(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

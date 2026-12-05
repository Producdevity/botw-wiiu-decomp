#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048fd80, data_10492c88, data_102a5688,
                            Token, data_10485ed4, data_10486d3c, data_102a5678,
                            Token, data_10485ed0, data_10486d38, data_102a5668);

extern "C" bool fn_032b53d0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

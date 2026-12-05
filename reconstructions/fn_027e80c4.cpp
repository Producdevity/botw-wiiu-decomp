#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048cffc, data_1048d000, data_10136be4,
                            Token, data_10485ed8, data_10486e88, data_10136bac,
                            Token, data_10485ed0, data_10486d38, data_10136b9c);

extern "C" bool fn_027e80c4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

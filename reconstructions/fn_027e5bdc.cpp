#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048cfcc, data_1048cfd0, data_1013624c,
                            Token, data_10485ed8, data_10486e88, data_1013623c,
                            Token, data_10485ed0, data_10486d38, data_1013622c);

extern "C" bool fn_027e5bdc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

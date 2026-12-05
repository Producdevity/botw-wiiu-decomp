#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048bb4c, data_1048bb48, data_100e543c,
                            Token, data_10485ed8, data_10486e88, data_100e542c,
                            Token, data_10485ed0, data_10486d38, data_100e541c);

extern "C" bool fn_02585ad4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

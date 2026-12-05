#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048b3d8, data_1048b3dc, data_100efc88,
                            Token, data_10485ed8, data_10486e88, data_100efc78,
                            Token, data_10485ed0, data_10486d38, data_100efc68);

extern "C" bool fn_025dbba4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

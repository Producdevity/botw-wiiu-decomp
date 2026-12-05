#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10487720, data_1048771c, data_1001dcd8,
                            Token, data_10485ed4, data_10486d3c, data_1001dc20,
                            Token, data_10485ed0, data_10486d38, data_1001dc10);

extern "C" bool fn_020ef0b8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

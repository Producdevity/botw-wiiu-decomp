#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10487f08, data_10487f0c, data_1003264c,
                            Token, data_10485ed4, data_10486d3c, data_1003263c,
                            Token, data_10485ed0, data_10486d38, data_1003262c);

extern "C" bool fn_02162a90(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

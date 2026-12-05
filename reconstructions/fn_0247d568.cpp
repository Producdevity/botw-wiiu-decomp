#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10486a9c, data_1048b0b0, data_100c0690,
                            Token, data_1048624c, data_104864ac, data_100c0668,
                            Token, data_1048623c, data_104864a8, data_100c0648);

extern "C" bool fn_0247d568(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

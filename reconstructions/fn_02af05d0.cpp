#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10486254, data_10486510, data_101a8838,
                            Token, data_1048624c, data_104864ac, data_101a87b0,
                            Token, data_1048623c, data_104864a8, data_101a8790);

extern "C" bool fn_02af05d0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

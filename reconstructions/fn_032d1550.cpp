#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048fdf4, data_10492d08, data_102a90a0,
                            Token, data_10487140, data_10489444, data_102a9080,
                            Token, data_1048713c, data_10489440, data_102a8fe0);

extern "C" bool fn_032d1550(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

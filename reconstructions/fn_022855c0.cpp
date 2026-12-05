#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10489438, data_1048943c, data_1006c83c,
                            Token, data_10487140, data_10489444, data_1006c81c,
                            Token, data_1048713c, data_10489440, data_1006c77c);

extern "C" bool fn_022855c0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

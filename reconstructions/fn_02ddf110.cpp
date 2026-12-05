#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_104913c0, data_104915ac, data_101ed7c4,
                            Token, data_10490e64, data_10490e68, data_101ed7b4,
                            Token, data_10490e5c, data_10490e60, data_101ed7a4);

extern "C" bool fn_02ddf110(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

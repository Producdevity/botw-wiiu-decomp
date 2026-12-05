#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1049054c, data_10490550, data_101bef34,
                            Token, data_10485cd8, data_10485cdc, data_101bef24,
                            Token, data_10485cd0, data_10485cd4, data_101bef14);

extern "C" bool fn_02c03038(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10485ce0, data_10485ce4, data_101a8fc0,
                            Token, data_10485cd8, data_10485cdc, data_101a8f60,
                            Token, data_10485cd0, data_10485cd4, data_101a8e70);

extern "C" bool fn_02af85a4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

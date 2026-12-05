#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10486df4, data_1049409c, data_102e729c,
                            Token, data_10485cd8, data_10485cdc, data_102e728c,
                            Token, data_10485cd0, data_10485cd4, data_102e727c);

extern "C" bool fn_03596720(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10486894, data_10486890, data_102ad1bc,
                            Token, data_10485cd8, data_10485cdc, data_102ad1ac,
                            Token, data_10485cd0, data_10485cd4, data_102ad19c);

extern "C" bool fn_03304e78(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10486e3c, data_10487328, data_102a03a8,
                            Token, data_10485cd8, data_10485cdc, data_102a0398,
                            Token, data_10485cd0, data_10485cd4, data_102a02b8);

extern "C" bool fn_032854f0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10486a90, data_10486a94, data_102b1f70,
                            Token, data_10485cd8, data_10485cdc, data_102b1f60,
                            Token, data_10485cd0, data_10485cd4, data_102b1d48);

extern "C" bool fn_0332e918(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

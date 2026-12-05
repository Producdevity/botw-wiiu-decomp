#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_104928cc, data_104928d0, data_10295298,
                            Token, data_10485cd8, data_10485cdc, data_10295248,
                            Token, data_10485cd0, data_10485cd4, data_10295238);

extern "C" bool fn_031f5e30(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10490bc8, data_104974e4, data_10354474,
                            Token, data_10490bb0, data_104974dc, data_10354464,
                            Token, data_10490ba8, data_10493bd0, data_10354434);

extern "C" bool fn_039f6efc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

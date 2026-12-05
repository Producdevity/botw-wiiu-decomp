#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10490d70, data_104928dc, data_1031d2c0,
                            Token, data_10486388, data_1049232c, data_1031d2b0,
                            Token, data_10486384, data_10492344, data_1031d238);

extern "C" bool fn_037d4b94(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

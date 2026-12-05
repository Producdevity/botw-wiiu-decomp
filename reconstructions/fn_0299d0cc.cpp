#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048e380, data_1048e384, data_1017670c,
                            Token, data_10485ed8, data_10486e88, data_101766fc,
                            Token, data_10485ed0, data_10486d38, data_101766ec);

extern "C" bool fn_0299d0cc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

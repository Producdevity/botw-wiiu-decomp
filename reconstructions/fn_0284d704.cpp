#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048d638, data_1048d63c, data_101456bc,
                            Token, data_10485ed8, data_10486e88, data_101456ac,
                            Token, data_10485ed0, data_10486d38, data_1014569c);

extern "C" bool fn_0284d704(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

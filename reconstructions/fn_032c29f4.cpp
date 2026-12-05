#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048d0a8, data_1048d0ac, data_102a7538,
                            Token, data_10485ed8, data_10486e88, data_102a7528,
                            Token, data_10485ed0, data_10486d38, data_102a7518);

extern "C" bool fn_032c29f4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

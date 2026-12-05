#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048dae0, data_1048dae4, data_10157fbc,
                            Token, data_10485ed8, data_10486e88, data_10157fac,
                            Token, data_10485ed0, data_10486d38, data_10157f9c);

extern "C" bool fn_028c70dc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

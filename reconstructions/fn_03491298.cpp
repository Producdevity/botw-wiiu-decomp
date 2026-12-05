#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048b6d4, data_1048b6d8, data_102c9dbc,
                            Token, data_10486598, data_10486cb0, data_102c9dac,
                            Token, data_10485e94, data_10486bf8, data_102c9d9c);

extern "C" bool fn_03491298(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

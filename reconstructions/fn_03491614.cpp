#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10486ce0, data_10486cdc, data_102c9e88,
                            Token, data_10486598, data_10486cb0, data_102c9e78,
                            Token, data_10485e94, data_10486bf8, data_102c9e68);

extern "C" bool fn_03491614(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

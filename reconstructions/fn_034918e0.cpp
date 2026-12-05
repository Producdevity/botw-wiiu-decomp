#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10486cc0, data_10486cbc, data_102c9f50,
                            Token, data_10486598, data_10486cb0, data_102c9f40,
                            Token, data_10485e94, data_10486bf8, data_102c9f30);

extern "C" bool fn_034918e0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

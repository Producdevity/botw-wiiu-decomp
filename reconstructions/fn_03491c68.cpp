#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10486e54, data_104893bc, data_102ca018,
                            Token, data_10486598, data_10486cb0, data_102ca008,
                            Token, data_10485e94, data_10486bf8, data_102c9ff8);

extern "C" bool fn_03491c68(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

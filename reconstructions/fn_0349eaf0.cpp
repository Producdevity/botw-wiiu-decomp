#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048c688, data_1048c684, data_102caef4,
                            Token, data_10486598, data_10486cb0, data_102caee4,
                            Token, data_10485e94, data_10486bf8, data_102caed4);

extern "C" bool fn_0349eaf0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

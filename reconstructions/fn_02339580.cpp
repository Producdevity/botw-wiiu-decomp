#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10489ebc, data_10489ec0, data_10087e1c,
                            Pointer, data_10489eb8, data_10489eb4, data_10087e0c,
                            Pointer, data_10485ed4, data_10486d3c, data_10087d84,
                            Pointer, data_10485ed0, data_10486d38, data_10087d74);

extern "C" bool fn_02339580(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

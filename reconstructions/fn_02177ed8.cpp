#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10488090, data_10488094, data_10036468,
                            Pointer, data_10487eb8, data_10487ebc, data_10036458,
                            Pointer, data_10485ed4, data_10486d3c, data_10036448,
                            Pointer, data_10485ed0, data_10486d38, data_10036438);

extern "C" bool fn_02177ed8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

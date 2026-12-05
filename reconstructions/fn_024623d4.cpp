#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048afb4, data_1048afb0, data_100bc074,
                            Pointer, data_1048afa8, data_1048afac, data_100bc064,
                            Pointer, data_10485ed4, data_10486d3c, data_100bc054,
                            Pointer, data_10485ed0, data_10486d38, data_100bc044);

extern "C" bool fn_024623d4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048d4c4, data_1048d4c8, data_10141604,
                            Pointer, data_10486fb0, data_1048d4a0, data_101415f4,
                            Pointer, data_10485ed8, data_10486e88, data_101415e4,
                            Pointer, data_10485ed0, data_10486d38, data_101415d4);

extern "C" bool fn_0283641c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

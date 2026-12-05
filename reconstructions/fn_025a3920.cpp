#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048bc90, data_1048bc94, data_100e9c4c,
                            Pointer, data_1048bc88, data_1048bc8c, data_100e9bfc,
                            Pointer, data_10485ed8, data_10486e88, data_100e9bec,
                            Pointer, data_10485ed0, data_10486d38, data_100e9bdc);

extern "C" bool fn_025a3920(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

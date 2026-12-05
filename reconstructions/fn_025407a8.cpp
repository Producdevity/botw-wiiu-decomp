#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048b7dc, data_1048b7e0, data_100da140,
                            Pointer, data_1048b7d4, data_1048b7d8, data_100da130,
                            Pointer, data_10485ed8, data_10486e88, data_100da120,
                            Pointer, data_10485ed0, data_10486d38, data_100da110);

extern "C" bool fn_025407a8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

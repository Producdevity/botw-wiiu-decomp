#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048c2d4, data_1048c2d8, data_10103c64,
                            Pointer, data_1048c218, data_1048c21c, data_10103c04,
                            Pointer, data_10485ed8, data_10486e88, data_10103bf4,
                            Pointer, data_10485ed0, data_10486d38, data_10103be4);

extern "C" bool fn_02665548(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

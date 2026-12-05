#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048d388, data_1048d38c, data_1013f150,
                            Pointer, data_1048d0d8, data_1048d0dc, data_1013f0d8,
                            Pointer, data_10485ed8, data_10486e88, data_1013f0c8,
                            Pointer, data_10485ed0, data_10486d38, data_1013f0b8);

extern "C" bool fn_02823f74(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

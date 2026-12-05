#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048bc48, data_1048bc4c, data_100e8c40,
                            Pointer, data_1048bc40, data_1048bc44, data_100e8c30,
                            Pointer, data_10485ed8, data_10486e88, data_100e8c20,
                            Pointer, data_10485ed0, data_10486d38, data_100e8c10);

extern "C" bool fn_0259ca64(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

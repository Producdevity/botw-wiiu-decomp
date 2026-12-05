#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048b9d8, data_1048b9dc, data_100e0090,
                            Pointer, data_1048b9a0, data_1048b9a4, data_100e0080,
                            Pointer, data_10485ed8, data_10486e88, data_100e0070,
                            Pointer, data_10485ed0, data_10486d38, data_100e0060);

extern "C" bool fn_02561894(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

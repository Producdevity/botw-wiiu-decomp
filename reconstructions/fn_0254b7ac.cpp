#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048b894, data_1048b890, data_100dc3d8,
                            Pointer, data_1048b880, data_1048b884, data_100dc3c8,
                            Pointer, data_10485ed8, data_10486e88, data_100dc3b8,
                            Pointer, data_10485ed0, data_10486d38, data_100dc3a8);

extern "C" bool fn_0254b7ac(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048b8b0, data_1048b8b4, data_100dcb9c,
                            Pointer, data_1048b8ac, data_1048b8a8, data_100dcb8c,
                            Pointer, data_10485ed8, data_10486e88, data_100dcb54,
                            Pointer, data_10485ed0, data_10486d38, data_100dcb44);

extern "C" bool fn_0254eb98(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

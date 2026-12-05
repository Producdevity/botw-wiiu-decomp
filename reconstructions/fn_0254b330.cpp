#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048b88c, data_1048b888, data_100dc254,
                            Pointer, data_1048b880, data_1048b884, data_100dc244,
                            Pointer, data_10485ed8, data_10486e88, data_100dc234,
                            Pointer, data_10485ed0, data_10486d38, data_100dc224);

extern "C" bool fn_0254b330(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

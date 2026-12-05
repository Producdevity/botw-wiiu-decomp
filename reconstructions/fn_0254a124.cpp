#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048b878, data_1048b87c, data_100dbf14,
                            Pointer, data_1048b854, data_1048b850, data_100dbf04,
                            Pointer, data_10485ed8, data_10486e88, data_100dbef4,
                            Pointer, data_10485ed0, data_10486d38, data_100dbee4);

extern "C" bool fn_0254a124(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

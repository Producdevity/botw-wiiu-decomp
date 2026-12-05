#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048cc6c, data_1048cc68, data_10127f64,
                            Pointer, data_1048b490, data_1048b494, data_10127f44,
                            Pointer, data_10485ed8, data_10486e88, data_10127f34,
                            Pointer, data_10485ed0, data_10486d38, data_10127f24);

extern "C" bool fn_02767300(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

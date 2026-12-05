#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048be5c, data_1048be60, data_100f29cc,
                            Pointer, data_1048b6fc, data_1048b700, data_100f29bc,
                            Pointer, data_10485ed8, data_10486e88, data_100f29ac,
                            Pointer, data_10485ed0, data_10486d38, data_100f299c);

extern "C" bool fn_025f64a8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

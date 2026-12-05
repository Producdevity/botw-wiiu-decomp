#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048e3a8, data_1048e3ac, data_101774f8,
                            Pointer, data_1048b61c, data_1048b618, data_10177490,
                            Pointer, data_10485ed8, data_10486e88, data_10177480,
                            Pointer, data_10485ed0, data_10486d38, data_10177470);

extern "C" bool fn_029a4420(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

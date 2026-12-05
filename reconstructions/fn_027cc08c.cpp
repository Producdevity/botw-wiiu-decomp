#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048cee0, data_1048cee4, data_10132874,
                            Pointer, data_1048b4f8, data_1048b4fc, data_10132864,
                            Pointer, data_10485ed8, data_10486e88, data_10132854,
                            Pointer, data_10485ed0, data_10486d38, data_101327dc);

extern "C" bool fn_027cc08c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

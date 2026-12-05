#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048ce50, data_1048ce54, data_1012ede4,
                            Pointer, data_1048b4f8, data_1048b4fc, data_1012edd4,
                            Pointer, data_10485ed8, data_10486e88, data_1012edc4,
                            Pointer, data_10485ed0, data_10486d38, data_1012edb4);

extern "C" bool fn_027a0be4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

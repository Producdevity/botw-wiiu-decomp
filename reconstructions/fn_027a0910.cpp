#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048ce48, data_1048ce4c, data_1012ebd0,
                            Pointer, data_1048b4f8, data_1048b4fc, data_1012ebc0,
                            Pointer, data_10485ed8, data_10486e88, data_1012ebb0,
                            Pointer, data_10485ed0, data_10486d38, data_1012eba0);

extern "C" bool fn_027a0910(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

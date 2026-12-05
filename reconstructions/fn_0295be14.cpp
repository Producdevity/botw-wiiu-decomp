#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048b200, data_1048cf40, data_1016d9f4,
                            Pointer, data_104892c8, data_1048b1fc, data_1016d9e4,
                            Pointer, data_10485ed8, data_10486e88, data_1016d9d4,
                            Pointer, data_10485ed0, data_10486d38, data_1016d9c4);

extern "C" bool fn_0295be14(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

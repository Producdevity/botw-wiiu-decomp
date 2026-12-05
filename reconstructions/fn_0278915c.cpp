#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048cde8, data_1048cdec, data_1012cbc8,
                            Pointer, data_1048cba8, data_1048cbac, data_1012cbb8,
                            Pointer, data_10485ed8, data_10486e88, data_1012cba8,
                            Pointer, data_10485ed0, data_10486d38, data_1012cb98);

extern "C" bool fn_0278915c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

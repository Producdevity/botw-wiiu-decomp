#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048cd98, data_1048cd9c, data_1012b7ac,
                            Pointer, data_1048b82c, data_1048b828, data_1012b79c,
                            Pointer, data_10485ed8, data_10486e88, data_1012b78c,
                            Pointer, data_10485ed0, data_10486d38, data_1012b77c);

extern "C" bool fn_0278055c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

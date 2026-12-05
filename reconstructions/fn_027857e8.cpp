#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048cdac, data_1048cda8, data_1012bf0c,
                            Pointer, data_1048b82c, data_1048b828, data_1012befc,
                            Pointer, data_10485ed8, data_10486e88, data_1012beec,
                            Pointer, data_10485ed0, data_10486d38, data_1012bedc);

extern "C" bool fn_027857e8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

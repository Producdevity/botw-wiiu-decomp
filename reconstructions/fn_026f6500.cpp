#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048c838, data_1048c834, data_10119400,
                            Pointer, data_1048bc40, data_1048bc44, data_101193f0,
                            Pointer, data_10485ed8, data_10486e88, data_101193e0,
                            Pointer, data_10485ed0, data_10486d38, data_101193d0);

extern "C" bool fn_026f6500(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

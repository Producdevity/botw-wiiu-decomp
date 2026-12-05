#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048e31c, data_1048e318, data_10174834,
                            Pointer, data_104892c8, data_1048b1fc, data_101747f4,
                            Pointer, data_10485ed8, data_10486e88, data_101747e4,
                            Pointer, data_10485ed0, data_10486d38, data_1017476c);

extern "C" bool fn_02988c80(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

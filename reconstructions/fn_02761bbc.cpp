#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048cc38, data_1048cc3c, data_10127268,
                            Pointer, data_1048cc30, data_1048cc34, data_10127208,
                            Pointer, data_10485ed8, data_10486e88, data_101271f8,
                            Pointer, data_10485ed0, data_10486d38, data_101271e8);

extern "C" bool fn_02761bbc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

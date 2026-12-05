#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048cc10, data_1048cc14, data_101269b0,
                            Pointer, data_1048b520, data_1048b524, data_10126970,
                            Pointer, data_10485ed8, data_10486e88, data_10126960,
                            Pointer, data_10485ed0, data_10486d38, data_10126950);

extern "C" bool fn_02760ae8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

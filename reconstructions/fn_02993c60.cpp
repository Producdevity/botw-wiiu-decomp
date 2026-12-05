#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048e350, data_1048e354, data_10175b28,
                            Pointer, data_1048b2b4, data_1048b2b8, data_10175b18,
                            Pointer, data_10485ed8, data_10486e88, data_10175b08,
                            Pointer, data_10485ed0, data_10486d38, data_10175af8);

extern "C" bool fn_02993c60(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

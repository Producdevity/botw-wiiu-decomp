#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048e344, data_1048e340, data_10175678,
                            Pointer, data_1048b2b4, data_1048b2b8, data_10175668,
                            Pointer, data_10485ed8, data_10486e88, data_10175658,
                            Pointer, data_10485ed0, data_10486d38, data_10175648);

extern "C" bool fn_029929e8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048b868, data_1048b86c, data_100dbbec,
                            Pointer, data_1048b85c, data_1048b858, data_100dbbdc,
                            Pointer, data_10485ed8, data_10486e88, data_100dbbcc,
                            Pointer, data_10485ed0, data_10486d38, data_100dbbbc);

extern "C" bool fn_02549578(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

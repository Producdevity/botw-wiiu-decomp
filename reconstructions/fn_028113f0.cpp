#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048d300, data_1048d304, data_1013c668,
                            Pointer, data_1048d2f8, data_1048d2fc, data_1013c648,
                            Pointer, data_10485ed8, data_10486e88, data_1013c638,
                            Pointer, data_10485ed0, data_10486d38, data_1013c628);

extern "C" bool fn_028113f0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

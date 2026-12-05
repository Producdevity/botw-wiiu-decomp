#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048cdfc, data_1048ce00, data_1012d094,
                            Pointer, data_1048b4f8, data_1048b4fc, data_1012d054,
                            Pointer, data_10485ed8, data_10486e88, data_1012d044,
                            Pointer, data_10485ed0, data_10486d38, data_1012d034);

extern "C" bool fn_0278c638(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

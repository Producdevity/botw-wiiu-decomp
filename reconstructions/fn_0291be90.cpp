#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048de44, data_1048de48, data_10164efc,
                            Pointer, data_1048de40, data_1048de3c, data_10164eec,
                            Pointer, data_10485ed8, data_10486e88, data_10164edc,
                            Pointer, data_10485ed0, data_10486d38, data_10164ecc);

extern "C" bool fn_0291be90(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

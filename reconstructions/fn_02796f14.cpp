#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048ce24, data_1048ce28, data_1012dd9c,
                            Pointer, data_1048b4f8, data_1048b4fc, data_1012dd8c,
                            Pointer, data_10485ed8, data_10486e88, data_1012dd7c,
                            Pointer, data_10485ed0, data_10486d38, data_1012dd6c);

extern "C" bool fn_02796f14(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

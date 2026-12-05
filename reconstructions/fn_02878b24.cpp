#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048d7f0, data_1048d7f4, data_1014b8d0,
                            Pointer, data_1048b520, data_1048b524, data_1014b890,
                            Pointer, data_10485ed8, data_10486e88, data_1014b880,
                            Pointer, data_10485ed0, data_10486d38, data_1014b870);

extern "C" bool fn_02878b24(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048b438, data_1048b43c, data_100cf170,
                            Pointer, data_104892c8, data_1048b1fc, data_100cf108,
                            Pointer, data_10485ed8, data_10486e88, data_100cf0f8,
                            Pointer, data_10485ed0, data_10486d38, data_100cf080);

extern "C" bool fn_024f7de4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

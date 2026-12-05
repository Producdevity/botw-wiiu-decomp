#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048bc28, data_1048bc2c, data_100e85d4,
                            Pointer, data_1048b288, data_1048b284, data_100e85c4,
                            Pointer, data_10485ed8, data_10486e88, data_100e85b4,
                            Pointer, data_10485ed0, data_10486d38, data_100e85a4);

extern "C" bool fn_025985f8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

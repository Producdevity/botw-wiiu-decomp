#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048b290, data_1048b28c, data_100c95e8,
                            Pointer, data_1048b288, data_1048b284, data_100c95c8,
                            Pointer, data_10485ed8, data_10486e88, data_100c95b8,
                            Pointer, data_10485ed0, data_10486d38, data_100c95a8);

extern "C" bool fn_024cf680(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

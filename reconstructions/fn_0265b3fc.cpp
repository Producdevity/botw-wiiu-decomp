#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048c260, data_1048c264, data_101023a8,
                            Pointer, data_1048b288, data_1048b284, data_10102398,
                            Pointer, data_10485ed8, data_10486e88, data_10102388,
                            Pointer, data_10485ed0, data_10486d38, data_10102378);

extern "C" bool fn_0265b3fc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

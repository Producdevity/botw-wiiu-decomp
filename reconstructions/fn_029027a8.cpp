#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048bbd8, data_1048bbdc, data_1015fc88,
                            Pointer, data_1048b288, data_1048b284, data_1015fc78,
                            Pointer, data_10485ed8, data_10486e88, data_1015fc68,
                            Pointer, data_10485ed0, data_10486d38, data_1015fc58);

extern "C" bool fn_029027a8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

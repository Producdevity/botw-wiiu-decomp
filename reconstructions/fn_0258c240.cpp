#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048bbe0, data_1048bbe4, data_100e6db0,
                            Pointer, data_1048bbd8, data_1048bbdc, data_100e6da0,
                            Pointer, data_1048b288, data_1048b284, data_100e6d90,
                            Token, data_10485ed8, data_10486e88, data_100e6d80,
                            Token, data_10485ed0, data_10486d38, data_100e6d70);

extern "C" bool fn_0258c240(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

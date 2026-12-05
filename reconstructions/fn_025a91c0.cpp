#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048bcb0, data_1048bcb4, data_100ea6c4,
                            Pointer, data_1048b288, data_1048b284, data_100ea6a4,
                            Pointer, data_10485ed8, data_10486e88, data_100ea694,
                            Pointer, data_10485ed0, data_10486d38, data_100ea684);

extern "C" bool fn_025a91c0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

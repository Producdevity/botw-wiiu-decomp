#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048b56c, data_1048b568, data_100d28ac,
                            Pointer, data_1048b288, data_1048b284, data_100d2864,
                            Pointer, data_10485ed8, data_10486e88, data_100d2854,
                            Pointer, data_10485ed0, data_10486d38, data_100d2844);

extern "C" bool fn_02509298(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

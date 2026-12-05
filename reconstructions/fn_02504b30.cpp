#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048b528, data_1048b52c, data_100d1b60,
                            Pointer, data_1048b520, data_1048b524, data_100d1b50,
                            Pointer, data_10485ed8, data_10486e88, data_100d1b40,
                            Pointer, data_10485ed0, data_10486d38, data_100d1b30);

extern "C" bool fn_02504b30(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

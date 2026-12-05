#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048df88, data_1048df84, data_101690e4,
                            Pointer, data_1048cf60, data_1048cf5c, data_101690d4,
                            Pointer, data_10485ed8, data_10486e88, data_101690c4,
                            Pointer, data_10485ed0, data_10486d38, data_101690b4);

extern "C" bool fn_029305b4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

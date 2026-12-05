#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048dd60, data_1048dd5c, data_101622c8,
                            Pointer, data_1048b5e0, data_1048b5e4, data_101622a8,
                            Pointer, data_10485ed8, data_10486e88, data_10162298,
                            Pointer, data_10485ed0, data_10486d38, data_10162288);

extern "C" bool fn_02910774(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

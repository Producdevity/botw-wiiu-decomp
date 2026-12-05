#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048ca50, data_1048ca54, data_1011fa48,
                            Pointer, data_1048b490, data_1048b494, data_1011fa18,
                            Pointer, data_10485ed8, data_10486e88, data_1011fa08,
                            Pointer, data_10485ed0, data_10486d38, data_1011f9f8);

extern "C" bool fn_027305d0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10486448, data_1048b62c, data_101ee914,
                            Pointer, data_10486418, data_1048b628, data_101ee904,
                            Pointer, data_10486218, data_1048b624, data_101ee8f4,
                            Pointer, data_10486204, data_1048b620, data_101ee8e4);

extern "C" bool fn_02de6af4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

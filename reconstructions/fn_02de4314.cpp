#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10486450, data_1048b630, data_101ee3f0,
                            Pointer, data_10486448, data_1048b62c, data_101ee3d0,
                            Pointer, data_10486418, data_1048b628, data_101ee3c0,
                            Token, data_10486218, data_1048b624, data_101ee3b0,
                            Token, data_10486204, data_1048b620, data_101ee3a0);

extern "C" bool fn_02de4314(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

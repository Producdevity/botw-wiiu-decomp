#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10486320, data_10486324, data_101e2954,
                            Pointer, data_10486330, data_10486334, data_101e2924,
                            Pointer, data_10485ce0, data_10485ce4, data_101e28e4,
                            Token, data_10485cd8, data_10485cdc, data_101e28d4,
                            Token, data_10485cd0, data_10485cd4, data_101e27e4);

extern "C" bool fn_02d4315c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

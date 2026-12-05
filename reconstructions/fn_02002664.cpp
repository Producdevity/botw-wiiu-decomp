#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10486470, data_10486474, data_10000c04,
                            Pointer, data_10486468, data_1048646c, data_10000bf4,
                            Pointer, data_10485ce0, data_10485ce4, data_10000be4,
                            Token, data_10485cd8, data_10485cdc, data_10000bd4,
                            Token, data_10485cd0, data_10485cd4, data_10000bc4);

extern "C" bool fn_02002664(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

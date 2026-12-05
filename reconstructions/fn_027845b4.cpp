#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048cda0, data_1048cda4, data_1012bd6c,
                            Pointer, data_1048cd98, data_1048cd9c, data_1012bd5c,
                            Pointer, data_1048b82c, data_1048b828, data_1012bd4c,
                            Token, data_10485ed8, data_10486e88, data_1012bd3c,
                            Token, data_10485ed0, data_10486d38, data_1012bd2c);

extern "C" bool fn_027845b4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

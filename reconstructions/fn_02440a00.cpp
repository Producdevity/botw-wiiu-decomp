#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048ada0, data_1048ad9c, data_100b5b88,
                            Pointer, data_10487130, data_10487158, data_100b5b50,
                            Pointer, data_10485ed4, data_10486d3c, data_100b5b40,
                            Pointer, data_10485ed0, data_10486d38, data_100b5b30);

extern "C" bool fn_02440a00(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

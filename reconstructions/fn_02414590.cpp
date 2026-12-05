#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048aaec, data_1048aaf0, data_100adee8,
                            Pointer, data_1048aad8, data_1048aad4, data_100aded8,
                            Pointer, data_104875b8, data_104875bc, data_100adec8,
                            Token, data_10485ed4, data_10486d3c, data_100adeb8,
                            Token, data_10485ed0, data_10486d38, data_100adea8);

extern "C" bool fn_02414590(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

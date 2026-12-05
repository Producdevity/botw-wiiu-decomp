#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048d108, data_1048d104, data_1013a8bc,
                            Pointer, data_1048d0e0, data_1048d0e4, data_1013a89c,
                            Pointer, data_1048d0d8, data_1048d0dc, data_1013a88c,
                            Token, data_10485ed8, data_10486e88, data_1013a87c,
                            Token, data_10485ed0, data_10486d38, data_1013a86c);

extern "C" bool fn_02805464(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10488ec8, data_10488ec4, data_1005c7c8,
                            Pointer, data_104882a8, data_104882a4, data_1005c7b8,
                            Pointer, data_104882a0, data_1048829c, data_1005c7a8,
                            Token, data_10485ed4, data_10486d3c, data_1005c798,
                            Token, data_10485ed0, data_10486d38, data_1005c788);

extern "C" bool fn_0222efa4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

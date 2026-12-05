#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10492148, data_1049214c, data_1024c8d4,
                            Pointer, data_10486708, data_10486fec, data_1024c8c4,
                            Pointer, data_10486700, data_10486f80, data_1024c8b4,
                            Token, data_104866fc, data_10486f7c, data_1024c8a4,
                            Token, data_104866f8, data_10486f78, data_1024c864);

extern "C" bool fn_02ffecac(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

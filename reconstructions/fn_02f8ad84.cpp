#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10491ec4, data_10491ec8, data_1023536c,
                            Pointer, data_10486708, data_10486fec, data_1023534c,
                            Pointer, data_10486700, data_10486f80, data_1023533c,
                            Token, data_104866fc, data_10486f7c, data_1023532c,
                            Token, data_104866f8, data_10486f78, data_10235254);

extern "C" bool fn_02f8ad84(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

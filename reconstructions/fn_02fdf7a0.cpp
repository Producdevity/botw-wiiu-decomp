#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10492124, data_10492128, data_1024837c,
                            Pointer, data_10486708, data_10486fec, data_1024836c,
                            Pointer, data_10486700, data_10486f80, data_1024835c,
                            Token, data_104866fc, data_10486f7c, data_1024834c,
                            Token, data_104866f8, data_10486f78, data_1024830c);

extern "C" bool fn_02fdf7a0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

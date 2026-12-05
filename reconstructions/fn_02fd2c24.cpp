#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10492118, data_1049211c, data_10244f3c,
                            Pointer, data_10486708, data_10486fec, data_10244f2c,
                            Pointer, data_10486700, data_10486f80, data_10244f1c,
                            Token, data_104866fc, data_10486f7c, data_10244f0c,
                            Token, data_104866f8, data_10486f78, data_10244dcc);

extern "C" bool fn_02fd2c24(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

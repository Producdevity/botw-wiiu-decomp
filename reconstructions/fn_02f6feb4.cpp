#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10492020, data_10492024, data_1023087c,
                            Pointer, data_10486708, data_10486fec, data_1023086c,
                            Pointer, data_10486700, data_10486f80, data_1023085c,
                            Token, data_104866fc, data_10486f7c, data_1023084c,
                            Token, data_104866f8, data_10486f78, data_1023080c);

extern "C" bool fn_02f6feb4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

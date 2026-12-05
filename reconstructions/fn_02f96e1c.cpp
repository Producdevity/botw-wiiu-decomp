#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1049208c, data_10492090, data_1023909c,
                            Pointer, data_10486708, data_10486fec, data_1023908c,
                            Pointer, data_10486700, data_10486f80, data_1023907c,
                            Token, data_104866fc, data_10486f7c, data_1023906c,
                            Token, data_104866f8, data_10486f78, data_1023902c);

extern "C" bool fn_02f96e1c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

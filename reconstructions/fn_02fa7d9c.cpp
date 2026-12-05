#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_104920c8, data_104920cc, data_1023e19c,
                            Pointer, data_10486708, data_10486fec, data_1023e18c,
                            Pointer, data_10486700, data_10486f80, data_1023e17c,
                            Token, data_104866fc, data_10486f7c, data_1023e16c,
                            Token, data_104866f8, data_10486f78, data_1023e12c);

extern "C" bool fn_02fa7d9c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

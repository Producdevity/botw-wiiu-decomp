#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_104920d0, data_104920d4, data_1023e860,
                            Pointer, data_10486708, data_10486fec, data_1023e850,
                            Pointer, data_10486700, data_10486f80, data_1023e840,
                            Token, data_104866fc, data_10486f7c, data_1023e830,
                            Token, data_104866f8, data_10486f78, data_1023e7f0);

extern "C" bool fn_02fa9c1c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

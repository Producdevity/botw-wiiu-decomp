#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_104917d0, data_104917d4, data_102592e4,
                            Pointer, data_10486708, data_10486fec, data_102592d4,
                            Pointer, data_10486700, data_10486f80, data_102592c4,
                            Token, data_104866fc, data_10486f7c, data_102592b4,
                            Token, data_104866f8, data_10486f78, data_10259274);

extern "C" bool fn_03044d38(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

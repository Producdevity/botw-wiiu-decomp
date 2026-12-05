#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_104920f8, data_104920fc, data_10246a14,
                            Pointer, data_10486708, data_10486fec, data_10246a04,
                            Pointer, data_10486700, data_10486f80, data_102469f4,
                            Token, data_104866fc, data_10486f7c, data_102469e4,
                            Token, data_104866f8, data_10486f78, data_102468d4);

extern "C" bool fn_02fd8aac(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

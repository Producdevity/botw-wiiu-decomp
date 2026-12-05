#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10492100, data_10492104, data_10244540,
                            Pointer, data_10486708, data_10486fec, data_10244530,
                            Pointer, data_10486700, data_10486f80, data_10244520,
                            Token, data_104866fc, data_10486f7c, data_10244510,
                            Token, data_104866f8, data_10486f78, data_102444d0);

extern "C" bool fn_02fce8e4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

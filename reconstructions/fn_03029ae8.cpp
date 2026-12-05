#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1049205c, data_10492060, data_10254690,
                            Pointer, data_10486708, data_10486fec, data_10254680,
                            Pointer, data_10486700, data_10486f80, data_10254670,
                            Token, data_104866fc, data_10486f7c, data_10254660,
                            Token, data_104866f8, data_10486f78, data_10254480);

extern "C" bool fn_03029ae8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

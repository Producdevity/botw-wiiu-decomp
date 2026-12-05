#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10492198, data_1049219c, data_10253614,
                            Pointer, data_10486708, data_10486fec, data_10253604,
                            Pointer, data_10486700, data_10486f80, data_102535f4,
                            Token, data_104866fc, data_10486f7c, data_102535e4,
                            Token, data_104866f8, data_10486f78, data_102535a4);

extern "C" bool fn_03021444(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

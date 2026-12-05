#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_104917fc, data_10491800, data_1022bc18,
                            Pointer, data_10486708, data_10486fec, data_1022bbf8,
                            Pointer, data_10486700, data_10486f80, data_1022bbe8,
                            Token, data_104866fc, data_10486f7c, data_1022bbd8,
                            Token, data_104866f8, data_10486f78, data_1022ba30);

extern "C" bool fn_02f4430c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1049176c, data_10491770, data_10243b14,
                            Pointer, data_10486708, data_10486fec, data_10243b04,
                            Pointer, data_10486700, data_10486f80, data_10243af4,
                            Token, data_104866fc, data_10486f7c, data_10243ae4,
                            Token, data_104866f8, data_10486f78, data_1024396c);

extern "C" bool fn_02fcca8c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1049175c, data_10491760, data_102492b0,
                            Pointer, data_10486708, data_10486fec, data_10249258,
                            Pointer, data_10486700, data_10486f80, data_10249248,
                            Token, data_104866fc, data_10486f7c, data_10249238,
                            Token, data_104866f8, data_10486f78, data_10249128);

extern "C" bool fn_02fe873c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

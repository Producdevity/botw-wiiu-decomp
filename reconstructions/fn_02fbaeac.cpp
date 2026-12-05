#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_104917c8, data_104917cc, data_10242234,
                            Pointer, data_10486708, data_10486fec, data_10242224,
                            Pointer, data_10486700, data_10486f80, data_10242214,
                            Token, data_104866fc, data_10486f7c, data_10242204,
                            Token, data_104866f8, data_10486f78, data_102421c4);

extern "C" bool fn_02fbaeac(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

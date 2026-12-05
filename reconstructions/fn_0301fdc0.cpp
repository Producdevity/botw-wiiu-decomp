#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10491928, data_1049192c, data_10252dd4,
                            Pointer, data_10486708, data_10486fec, data_10252dc4,
                            Pointer, data_10486700, data_10486f80, data_10252db4,
                            Token, data_104866fc, data_10486f7c, data_10252da4,
                            Token, data_104866f8, data_10486f78, data_10252bc4);

extern "C" bool fn_0301fdc0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

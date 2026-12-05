#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10492158, data_1049215c, data_1024db74,
                            Pointer, data_10486708, data_10486fec, data_1024daec,
                            Pointer, data_10486700, data_10486f80, data_1024dadc,
                            Token, data_104866fc, data_10486f7c, data_1024dacc,
                            Token, data_104866f8, data_10486f78, data_1024da8c);

extern "C" bool fn_03007fb0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

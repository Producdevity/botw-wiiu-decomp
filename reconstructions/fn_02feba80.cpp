#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1049181c, data_1049213c, data_1024a3f4,
                            Pointer, data_10486708, data_10486fec, data_1024a3e4,
                            Pointer, data_10486700, data_10486f80, data_1024a3d4,
                            Token, data_104866fc, data_10486f7c, data_1024a3c4,
                            Token, data_104866f8, data_10486f78, data_1024a284);

extern "C" bool fn_02feba80(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

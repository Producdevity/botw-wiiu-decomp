#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_104921e0, data_104921e4, data_1025646c,
                            Pointer, data_10486708, data_10486fec, data_1025645c,
                            Pointer, data_10486700, data_10486f80, data_1025644c,
                            Token, data_104866fc, data_10486f7c, data_1025643c,
                            Token, data_104866f8, data_10486f78, data_10256394);

extern "C" bool fn_03031cd0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_104917e8, data_104917ec, data_1022e50c,
                            Pointer, data_10486708, data_10486fec, data_1022e4fc,
                            Pointer, data_10486700, data_10486f80, data_1022e4ec,
                            Token, data_104866fc, data_10486f7c, data_1022e4dc,
                            Token, data_104866f8, data_10486f78, data_1022e2ec);

extern "C" bool fn_02f5c6ec(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

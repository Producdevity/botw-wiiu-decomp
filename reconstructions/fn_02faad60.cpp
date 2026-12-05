#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_104920d8, data_104920dc, data_1023f10c,
                            Pointer, data_10486708, data_10486fec, data_1023f0fc,
                            Pointer, data_10486700, data_10486f80, data_1023f0ec,
                            Token, data_104866fc, data_10486f7c, data_1023f0dc,
                            Token, data_104866f8, data_10486f78, data_1023f09c);

extern "C" bool fn_02faad60(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

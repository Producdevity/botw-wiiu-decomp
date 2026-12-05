#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_104917e0, data_104917e4, data_1024f73c,
                            Pointer, data_10486708, data_10486fec, data_1024f72c,
                            Pointer, data_10486700, data_10486f80, data_1024f71c,
                            Token, data_104866fc, data_10486f7c, data_1024f70c,
                            Token, data_104866f8, data_10486f78, data_1024f6cc);

extern "C" bool fn_0300e064(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

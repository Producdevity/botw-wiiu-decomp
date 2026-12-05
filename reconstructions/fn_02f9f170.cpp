#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_104920b0, data_104920b4, data_1023b5d4,
                            Pointer, data_10486708, data_10486fec, data_1023b5c4,
                            Pointer, data_10486700, data_10486f80, data_1023b5b4,
                            Token, data_104866fc, data_10486f7c, data_1023b5a4,
                            Token, data_104866f8, data_10486f78, data_1023b564);

extern "C" bool fn_02f9f170(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

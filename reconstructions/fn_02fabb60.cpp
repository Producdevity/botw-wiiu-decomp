#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_104920e0, data_104920e4, data_1023f7dc,
                            Pointer, data_10486708, data_10486fec, data_1023f7cc,
                            Pointer, data_10486700, data_10486f80, data_1023f7bc,
                            Token, data_104866fc, data_10486f7c, data_1023f7ac,
                            Token, data_104866f8, data_10486f78, data_1023f76c);

extern "C" bool fn_02fabb60(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

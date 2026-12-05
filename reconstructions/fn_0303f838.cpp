#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_104921e8, data_104921ec, data_102580dc,
                            Pointer, data_10486708, data_10486fec, data_102580cc,
                            Pointer, data_10486700, data_10486f80, data_102580bc,
                            Token, data_104866fc, data_10486f7c, data_102580ac,
                            Token, data_104866f8, data_10486f78, data_10258004);

extern "C" bool fn_0303f838(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_104920c0, data_104920c4, data_1023d394,
                            Pointer, data_10486708, data_10486fec, data_1023d384,
                            Pointer, data_10486700, data_10486f80, data_1023d374,
                            Token, data_104866fc, data_10486f7c, data_1023d364,
                            Token, data_104866f8, data_10486f78, data_1023d324);

extern "C" bool fn_02fa5588(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

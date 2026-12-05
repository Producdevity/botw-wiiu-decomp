#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10491808, data_1049180c, data_102323dc,
                            Pointer, data_10486708, data_10486fec, data_102323cc,
                            Pointer, data_10486700, data_10486f80, data_102323bc,
                            Token, data_104866fc, data_10486f7c, data_102323ac,
                            Token, data_104866f8, data_10486f78, data_1023236c);

extern "C" bool fn_02f7c9a4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_104916c4, data_104916c8, data_1023c3c4,
                            Pointer, data_10486708, data_10486fec, data_1023c3b4,
                            Pointer, data_10486700, data_10486f80, data_1023c3a4,
                            Token, data_104866fc, data_10486f7c, data_1023c394,
                            Token, data_104866f8, data_10486f78, data_1023c2ec);

extern "C" bool fn_02fa45dc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048840c, data_10488410, data_1023669c,
                            Pointer, data_10486708, data_10486fec, data_1023668c,
                            Pointer, data_10486700, data_10486f80, data_1023667c,
                            Token, data_104866fc, data_10486f7c, data_1023666c,
                            Token, data_104866f8, data_10486f78, data_102365c4);

extern "C" bool fn_02f8db54(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

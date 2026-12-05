#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10488414, data_10488418, data_10235d14,
                            Pointer, data_10486708, data_10486fec, data_10235d04,
                            Pointer, data_10486700, data_10486f80, data_10235cf4,
                            Token, data_104866fc, data_10486f7c, data_10235ce4,
                            Token, data_104866f8, data_10486f78, data_10235c3c);

extern "C" bool fn_02f8c718(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

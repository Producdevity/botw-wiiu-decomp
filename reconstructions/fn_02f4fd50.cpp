#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_104917d8, data_104917dc, data_1022d9a4,
                            Pointer, data_10486708, data_10486fec, data_1022d994,
                            Pointer, data_10486700, data_10486f80, data_1022d984,
                            Token, data_104866fc, data_10486f7c, data_1022d974,
                            Token, data_104866f8, data_10486f78, data_1022d934);

extern "C" bool fn_02f4fd50(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

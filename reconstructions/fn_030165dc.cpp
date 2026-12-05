#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10491938, data_1049193c, data_10251704,
                            Pointer, data_10486708, data_10486fec, data_102516e4,
                            Pointer, data_10486700, data_10486f80, data_102516d4,
                            Token, data_104866fc, data_10486f7c, data_102516c4,
                            Token, data_104866f8, data_10486f78, data_102515b4);

extern "C" bool fn_030165dc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

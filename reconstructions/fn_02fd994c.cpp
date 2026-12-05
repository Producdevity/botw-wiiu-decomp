#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10488444, data_10488448, data_102472b4,
                            Pointer, data_10486708, data_10486fec, data_102472a4,
                            Pointer, data_10486700, data_10486f80, data_10247294,
                            Token, data_104866fc, data_10486f7c, data_10247284,
                            Token, data_104866f8, data_10486f78, data_10247244);

extern "C" bool fn_02fd994c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

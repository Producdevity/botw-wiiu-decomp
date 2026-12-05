#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10491e58, data_10491e54, data_10232b64,
                            Pointer, data_10486708, data_10486fec, data_10232b54,
                            Pointer, data_10486700, data_10486f80, data_10232b44,
                            Token, data_104866fc, data_10486f7c, data_10232b34,
                            Token, data_104866f8, data_10486f78, data_10232a8c);

extern "C" bool fn_02f7e388(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_104921a0, data_104921a4, data_10253d0c,
                            Pointer, data_10486708, data_10486fec, data_10253cfc,
                            Pointer, data_10486700, data_10486f80, data_10253cec,
                            Token, data_104866fc, data_10486f7c, data_10253cdc,
                            Token, data_104866f8, data_10486f78, data_10253c9c);

extern "C" bool fn_030231bc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

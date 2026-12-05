#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10491eb8, data_10491ebc, data_10247a34,
                            Pointer, data_10486708, data_10486fec, data_10247a24,
                            Pointer, data_10486700, data_10486f80, data_10247a14,
                            Token, data_104866fc, data_10486f7c, data_10247a04,
                            Token, data_104866f8, data_10486f78, data_102478f4);

extern "C" bool fn_02fde614(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

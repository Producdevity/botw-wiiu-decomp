#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10492098, data_1049209c, data_10239eb4,
                            Pointer, data_10486708, data_10486fec, data_10239ea4,
                            Pointer, data_10486700, data_10486f80, data_10239e94,
                            Token, data_104866fc, data_10486f7c, data_10239e84,
                            Token, data_104866f8, data_10486f78, data_10239ddc);

extern "C" bool fn_02f9b1f4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

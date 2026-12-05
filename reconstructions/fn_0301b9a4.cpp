#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10492190, data_10492194, data_10252194,
                            Pointer, data_10486708, data_10486fec, data_10252184,
                            Pointer, data_10486700, data_10486f80, data_10252174,
                            Token, data_104866fc, data_10486f7c, data_10252164,
                            Token, data_104866f8, data_10486f78, data_10252044);

extern "C" bool fn_0301b9a4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

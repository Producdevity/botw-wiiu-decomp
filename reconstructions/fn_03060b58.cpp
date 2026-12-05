#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10490d74, data_10492244, data_1025acfc,
                            Pointer, data_10486700, data_10486f80, data_1025acac,
                            Pointer, data_104866fc, data_10486f7c, data_1025ac9c,
                            Pointer, data_104866f8, data_10486f78, data_1025ac5c);

extern "C" bool fn_03060b58(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10491edc, data_10492120, data_10245fac,
                            Pointer, data_10486708, data_10486fec, data_10245f9c,
                            Pointer, data_10486700, data_10486f80, data_10245f8c,
                            Token, data_104866fc, data_10486f7c, data_10245f7c,
                            Token, data_104866f8, data_10486f78, data_10245f3c);

extern "C" bool fn_02fd5e5c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

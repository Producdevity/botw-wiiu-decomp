#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10492040, data_10492044, data_10234bdc,
                            Pointer, data_10486708, data_10486fec, data_10234bcc,
                            Pointer, data_10486700, data_10486f80, data_10234bbc,
                            Token, data_104866fc, data_10486f7c, data_10234bac,
                            Token, data_104866f8, data_10486f78, data_10234b6c);

extern "C" bool fn_02f8778c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

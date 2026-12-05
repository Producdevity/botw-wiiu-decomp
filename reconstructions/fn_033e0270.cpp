#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3_NONZERO(Chain,
                                    Pointer, data_10492648, data_10493a78, data_102bd080,
                                    Pointer, data_1049264c, data_10493ae0, data_102bd140,
                                    Pointer, data_10486774, data_10493ad4, data_102bcf30);

extern "C" bool fn_033e0270(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

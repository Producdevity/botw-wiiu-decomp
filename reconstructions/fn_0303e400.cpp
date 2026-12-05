#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10490e98, data_10491ec0, data_102577b8,
                            Pointer, data_10486708, data_10486fec, data_102577a8,
                            Pointer, data_10486700, data_10486f80, data_10257798,
                            Token, data_104866fc, data_10486f7c, data_10257788,
                            Token, data_104866f8, data_10486f78, data_10257610);

extern "C" bool fn_0303e400(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10492134, data_10492138, data_10249bd4,
                            Pointer, data_10486708, data_10486fec, data_10249bc4,
                            Pointer, data_10486700, data_10486f80, data_10249bb4,
                            Token, data_104866fc, data_10486f7c, data_10249ba4,
                            Token, data_104866f8, data_10486f78, data_10249b64);

extern "C" bool fn_02fe9c94(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

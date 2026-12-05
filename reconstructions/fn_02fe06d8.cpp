#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1049212c, data_10492130, data_10248a1c,
                            Pointer, data_10486708, data_10486fec, data_10248a0c,
                            Pointer, data_10486700, data_10486f80, data_102489fc,
                            Token, data_104866fc, data_10486f7c, data_102489ec,
                            Token, data_104866f8, data_10486f78, data_102489ac);

extern "C" bool fn_02fe06d8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

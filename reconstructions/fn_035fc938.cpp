#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10492248, data_10495b3c, data_102f729c,
                            Pointer, data_10486700, data_10486f80, data_102f728c,
                            Pointer, data_104866fc, data_10486f7c, data_102f727c,
                            Pointer, data_104866f8, data_10486f78, data_102f716c);

extern "C" bool fn_035fc938(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

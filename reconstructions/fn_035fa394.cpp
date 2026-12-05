#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10492200, data_10492204, data_102f6be4,
                            Pointer, data_10486700, data_10486f80, data_102f6bd4,
                            Pointer, data_104866fc, data_10486f7c, data_102f6bc4,
                            Pointer, data_104866f8, data_10486f78, data_102f6b84);

extern "C" bool fn_035fa394(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

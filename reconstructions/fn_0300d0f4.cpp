#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10486708, data_10486fec, data_1024f0a8,
                            Pointer, data_10486700, data_10486f80, data_1024f098,
                            Pointer, data_104866fc, data_10486f7c, data_1024f088,
                            Pointer, data_104866f8, data_10486f78, data_1024efd8);

extern "C" bool fn_0300d0f4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

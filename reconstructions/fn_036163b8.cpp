#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104921f8, data_104921fc, data_102fae0c,
                            Pointer, data_10486700, data_10486f80, data_102fad94,
                            Pointer, data_104866fc, data_10486f7c, data_102fad84,
                            Pointer, data_104866f8, data_10486f78, data_102fac74);

extern "C" bool fn_036163b8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

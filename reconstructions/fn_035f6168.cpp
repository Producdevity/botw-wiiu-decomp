#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10486f70, data_10486f74, data_102f575c,
                            Pointer, data_10486700, data_10486f80, data_102f574c,
                            Pointer, data_104866fc, data_10486f7c, data_102f573c,
                            Pointer, data_104866f8, data_10486f78, data_102f5694);

extern "C" bool fn_035f6168(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

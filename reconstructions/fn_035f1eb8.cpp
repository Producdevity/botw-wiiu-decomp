#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10490b18, data_10490b1c, data_102f3d1c,
                            Pointer, data_10486700, data_10486f80, data_102f3d0c,
                            Pointer, data_104866fc, data_10486f7c, data_102f3cfc,
                            Pointer, data_104866f8, data_10486f78, data_102f3cbc);

extern "C" bool fn_035f1eb8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

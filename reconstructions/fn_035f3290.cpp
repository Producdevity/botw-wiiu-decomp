#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10486f94, data_10488388, data_102f510c,
                            Pointer, data_10486700, data_10486f80, data_102f50fc,
                            Pointer, data_104866fc, data_10486f7c, data_102f50ec,
                            Pointer, data_104866f8, data_10486f78, data_102f50ac);

extern "C" bool fn_035f3290(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

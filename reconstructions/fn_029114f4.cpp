#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048dd64, data_1048dd68, data_10162594,
                            Pointer, data_1048b490, data_1048b494, data_10162584,
                            Pointer, data_10485ed8, data_10486e88, data_10162574,
                            Pointer, data_10485ed0, data_10486d38, data_10162564);

extern "C" bool fn_029114f4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

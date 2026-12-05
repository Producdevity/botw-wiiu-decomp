#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10492240, data_104922d0, data_102f7e04,
                            Pointer, data_10486700, data_10486f80, data_102f7df4,
                            Pointer, data_104866fc, data_10486f7c, data_102f7de4,
                            Pointer, data_104866f8, data_10486f78, data_102f7da4);

extern "C" bool fn_03601dd0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10492250, data_10495b34, data_102f3754,
                            Pointer, data_10486700, data_10486f80, data_102f3744,
                            Pointer, data_104866fc, data_10486f7c, data_102f3734,
                            Pointer, data_104866f8, data_10486f78, data_102f368c);

extern "C" bool fn_035ef4d4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

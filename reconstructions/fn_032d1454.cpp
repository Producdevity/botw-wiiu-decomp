#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048fdf0, data_10492d04, data_102a9090,
                            Pointer, data_104895a0, data_104895a4, data_102a9000,
                            Pointer, data_10485ed4, data_10486d3c, data_102a8ff0,
                            Pointer, data_10485ed0, data_10486d38, data_102a8fe0);

extern "C" bool fn_032d1454(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048fde4, data_10492cf8, data_102a87b4,
                            Pointer, data_1048fde0, data_10492cf4, data_102a87a4,
                            Pointer, data_10485ed4, data_10486d3c, data_102a8774,
                            Pointer, data_10485ed0, data_10486d38, data_102a8764);

extern "C" bool fn_032cd088(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

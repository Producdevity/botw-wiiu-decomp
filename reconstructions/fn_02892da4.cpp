#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048d950, data_1048d954, data_1014ff58,
                            Pointer, data_1048b1b4, data_1048b1b8, data_1014ff28,
                            Pointer, data_10485ed8, data_10486e88, data_1014ff18,
                            Pointer, data_10485ed0, data_10486d38, data_1014ff08);

extern "C" bool fn_02892da4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

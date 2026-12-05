#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048dd14, data_1048dd18, data_10160c94,
                            Pointer, data_1048b1a4, data_1048b1a8, data_10160c84,
                            Pointer, data_10485ed8, data_10486e88, data_10160c74,
                            Pointer, data_10485ed0, data_10486d38, data_10160c64);

extern "C" bool fn_029078b8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048cab0, data_1048caac, data_10120fa0,
                            Pointer, data_1048b288, data_1048b284, data_10120f90,
                            Pointer, data_10485ed8, data_10486e88, data_10120f80,
                            Pointer, data_10485ed0, data_10486d38, data_10120f70);

extern "C" bool fn_0273a220(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

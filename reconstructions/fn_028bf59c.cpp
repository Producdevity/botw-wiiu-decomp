#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048db34, data_1048db30, data_1015724c,
                            Pointer, data_1048daa0, data_1048daa4, data_1015722c,
                            Pointer, data_10485ed8, data_10486e88, data_1015721c,
                            Pointer, data_10485ed0, data_10486d38, data_1015720c);

extern "C" bool fn_028bf59c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

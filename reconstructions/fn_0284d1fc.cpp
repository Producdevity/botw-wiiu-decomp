#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048d640, data_1048d644, data_10145550,
                            Pointer, data_1048d638, data_1048d63c, data_10145540,
                            Pointer, data_10485ed8, data_10486e88, data_10145530,
                            Pointer, data_10485ed0, data_10486d38, data_10145520);

extern "C" bool fn_0284d1fc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

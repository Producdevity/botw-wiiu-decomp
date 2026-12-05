#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048d758, data_1048d75c, data_10148958,
                            Pointer, data_1048d718, data_1048d71c, data_10148948,
                            Pointer, data_10485ed8, data_10486e88, data_10148938,
                            Pointer, data_10485ed0, data_10486d38, data_10148928);

extern "C" bool fn_028626e0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

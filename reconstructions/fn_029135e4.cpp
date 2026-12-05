#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048dd7c, data_1048dd80, data_10162cf0,
                            Pointer, data_1048dd74, data_1048dd78, data_10162ce0,
                            Pointer, data_10485ed8, data_10486e88, data_10162cd0,
                            Pointer, data_10485ed0, data_10486d38, data_10162cc0);

extern "C" bool fn_029135e4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

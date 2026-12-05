#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10489298, data_10489294, data_10068150,
                            Pointer, data_10487958, data_10487954, data_10068140,
                            Pointer, data_10485ed4, data_10486d3c, data_10068130,
                            Pointer, data_10485ed0, data_10486d38, data_10068120);

extern "C" bool fn_0226e228(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

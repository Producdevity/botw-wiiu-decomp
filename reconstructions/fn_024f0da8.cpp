#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048b434, data_1048b430, data_100ce1dc,
                            Pointer, data_1048b3d8, data_1048b3dc, data_100ce1cc,
                            Pointer, data_10485ed8, data_10486e88, data_100ce1bc,
                            Pointer, data_10485ed0, data_10486d38, data_100ce1ac);

extern "C" bool fn_024f0da8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048d5d4, data_1048d5d0, data_10143bb8,
                            Pointer, data_1048d0d8, data_1048d0dc, data_10143ba8,
                            Pointer, data_10485ed8, data_10486e88, data_10143b98,
                            Pointer, data_10485ed0, data_10486d38, data_10143b88);

extern "C" bool fn_02843aac(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

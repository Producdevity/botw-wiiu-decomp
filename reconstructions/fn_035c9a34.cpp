#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104957cc, data_104957d0, data_102eac18,
                            Pointer, data_10486418, data_1048b628, data_102eac08,
                            Pointer, data_10486218, data_1048b624, data_102eabf8,
                            Pointer, data_10486204, data_1048b620, data_102eabb8);

extern "C" bool fn_035c9a34(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

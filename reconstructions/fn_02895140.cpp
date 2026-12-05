#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048d97c, data_1048d978, data_101505fc,
                            Pointer, data_1048b1b4, data_1048b1b8, data_101505ec,
                            Pointer, data_10485ed8, data_10486e88, data_101505dc,
                            Pointer, data_10485ed0, data_10486d38, data_101505cc);

extern "C" bool fn_02895140(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

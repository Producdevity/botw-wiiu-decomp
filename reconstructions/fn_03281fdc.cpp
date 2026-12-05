#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10487320, data_10487324, data_1029f7e8,
                            Pointer, data_10486e3c, data_10487328, data_1029f7d8,
                            Pointer, data_10485cd8, data_10485cdc, data_1029f7c8,
                            Pointer, data_10485cd0, data_10485cd4, data_1029f7b8);

extern "C" bool fn_03281fdc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

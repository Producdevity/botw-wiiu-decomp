#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048ce6c, data_1048ce68, data_1012f4a4,
                            Pointer, data_1048b4f8, data_1048b4fc, data_1012f474,
                            Pointer, data_10485ed8, data_10486e88, data_1012f464,
                            Pointer, data_10485ed0, data_10486d38, data_1012f454);

extern "C" bool fn_027a6938(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

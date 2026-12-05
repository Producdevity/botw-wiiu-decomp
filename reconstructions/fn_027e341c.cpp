#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048cf80, data_1048cf7c, data_10135778,
                            Pointer, data_1048c4fc, data_1048c500, data_10135768,
                            Pointer, data_10485ed8, data_10486e88, data_10135758,
                            Pointer, data_10485ed0, data_10486d38, data_10135748);

extern "C" bool fn_027e341c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

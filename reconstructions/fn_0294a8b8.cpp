#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048e108, data_1048e10c, data_1016cad8,
                            Pointer, data_1048bc40, data_1048bc44, data_1016cab8,
                            Pointer, data_10485ed8, data_10486e88, data_1016caa8,
                            Pointer, data_10485ed0, data_10486d38, data_1016ca98);

extern "C" bool fn_0294a8b8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048cba0, data_1048cba4, data_10124ce8,
                            Pointer, data_1048b288, data_1048b284, data_10124cc8,
                            Pointer, data_10485ed8, data_10486e88, data_10124cb8,
                            Pointer, data_10485ed0, data_10486d38, data_10124c40);

extern "C" bool fn_027579fc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

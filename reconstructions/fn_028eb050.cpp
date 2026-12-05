#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048dbec, data_1048dbe8, data_1015c54c,
                            Pointer, data_1048b288, data_1048b284, data_1015c53c,
                            Pointer, data_10485ed8, data_10486e88, data_1015c52c,
                            Pointer, data_10485ed0, data_10486d38, data_1015c51c);

extern "C" bool fn_028eb050(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

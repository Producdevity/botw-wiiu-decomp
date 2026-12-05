#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048daf8, data_1048dafc, data_10155a60,
                            Pointer, data_1048a784, data_1048b7c8, data_10155a50,
                            Pointer, data_10485ed8, data_10486e88, data_10155a40,
                            Pointer, data_10485ed0, data_10486d38, data_10155a30);

extern "C" bool fn_028b2d54(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

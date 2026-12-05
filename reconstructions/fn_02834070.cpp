#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048d4bc, data_1048d4c0, data_101412e8,
                            Pointer, data_1048b1d4, data_1048b1d8, data_10141290,
                            Pointer, data_10485ed8, data_10486e88, data_10141280,
                            Pointer, data_10485ed0, data_10486d38, data_10141270);

extern "C" bool fn_02834070(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

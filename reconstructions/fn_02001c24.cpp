#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10486338, data_1048633c, data_10000628,
                            Pointer, data_10486328, data_1048632c, data_10000618,
                            Pointer, data_10485cd8, data_10485cdc, data_10000608,
                            Pointer, data_10485cd0, data_10485cd4, data_100005f8);

extern "C" bool fn_02001c24(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

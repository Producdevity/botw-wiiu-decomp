#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048bf04, data_1048bf08, data_100f5064,
                            Pointer, data_1048be28, data_1048be24, data_100f5054,
                            Pointer, data_1048bc40, data_1048bc44, data_100f5034,
                            Token, data_10485ed8, data_10486e88, data_100f5024,
                            Token, data_10485ed0, data_10486d38, data_100f5014);

extern "C" bool fn_026056f4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

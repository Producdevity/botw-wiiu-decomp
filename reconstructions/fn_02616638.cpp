#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048bfc4, data_1048bfc8, data_100f763c,
                            Pointer, data_1048bfbc, data_1048bfc0, data_100f762c,
                            Pointer, data_1048bfac, data_1048bfb0, data_100f761c,
                            Token, data_10485ed8, data_10486e88, data_100f760c,
                            Token, data_10485ed0, data_10486d38, data_100f75fc);

extern "C" bool fn_02616638(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

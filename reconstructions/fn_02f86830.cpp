#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10492038, data_1049203c, data_10234504,
                            Pointer, data_10486708, data_10486fec, data_102344f4,
                            Pointer, data_10486700, data_10486f80, data_102344e4,
                            Token, data_104866fc, data_10486f7c, data_102344d4,
                            Token, data_104866f8, data_10486f78, data_1023442c);

extern "C" bool fn_02f86830(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

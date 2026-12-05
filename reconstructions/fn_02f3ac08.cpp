#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10491fec, data_10491ff0, data_1022aa20,
                            Pointer, data_10486708, data_10486fec, data_1022aa10,
                            Pointer, data_10486700, data_10486f80, data_1022aa00,
                            Token, data_104866fc, data_10486f7c, data_1022a9f0,
                            Token, data_104866f8, data_10486f78, data_1022a9b0);

extern "C" bool fn_02f3ac08(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

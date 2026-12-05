#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048fc70, data_104905d4, data_101b931c,
                            Pointer, data_1048fbf8, data_10490558, data_101b930c,
                            Pointer, data_1048fbdc, data_10490534, data_101b92fc,
                            Token, data_10485ed4, data_10486d3c, data_101b92ec,
                            Token, data_10485ed0, data_10486d38, data_101b92dc);

extern "C" bool fn_02bcc0d8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

#include "botw/teardown.h"

extern "C" void* fn_03a2f710(void* context, void* member, unsigned value);

extern "C" void* fn_03a2f84c(void* context, void* member, unsigned value) {
    return fn_03a2f710(context, member, value);
}

extern "C" void fn_03a30ec8() {}

extern "C" void fn_03c54210(void* object, unsigned flags);

extern "C" void fn_03a324c8(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_03c54210, 0, 0>(object, release_flags);
}

extern "C" bool fn_03a3251c(const unsigned char* left, const unsigned char* right) {
    for (unsigned int index = 0; index < 24; ++index) {
        if (left[index] != right[index])
            return false;
        if (left[index] == 0)
            break;
    }
    return true;
}

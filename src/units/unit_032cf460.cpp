#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"
#include "botw/lookup_payload.h"

extern "C" void fn_032cfb3c(void* object, unsigned flags);

extern "C" void fn_032cea2c(void* object, unsigned flags) {
    teardown::destroy<fn_032cfb3c, 0, 0>(object, flags);
}

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048fdec, data_10492d00, data_102a8c2c, Pointer,
                            data_1048fde8, data_10492cfc, data_102a8c1c, Pointer, data_10485ed4,
                            data_10486d3c, data_102a8bfc, Pointer, data_10485ed0, data_10486d38,
                            data_102a8bec);

extern "C" bool fn_032cf4e0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

namespace {
struct Owner {
    char unknown_0[0x123C];
    unsigned char* flag;
};
} // namespace

extern "C" int data_1054d368;

extern "C" int data_1054d390;

extern "C" int* fn_032cf8fc(void* object) {
    Owner* owner = (Owner*)object;
    if (*owner->flag != 0) {
        return &data_1054d368;
    }
    return &data_1054d390;
}

namespace {
struct FlagSelectTarget {
    char unknown_0[0x123C];
    unsigned char* flag;
};
} // namespace

extern "C" int data_1054d374;

extern "C" int data_1054d39c;

extern "C" int* fn_032cf920(void* owner) {
    FlagSelectTarget* object = static_cast<FlagSelectTarget*>(owner);
    if (*object->flag != 0) {
        return &data_1054d374;
    }
    return &data_1054d39c;
}

extern "C" bool fn_032cf944(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_032cf988(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<8>(owner, output, key);
}

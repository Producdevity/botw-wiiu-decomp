#include "botw/virtual_callback_forwarding.h"

typedef int s32;

extern "C" void fn_02118ee8(void*);

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_1008ee00;

namespace {
struct SubobjectOwner {
    unsigned char unknown_0[0x8C];
    unsigned char member_8c[1];
};

struct TypeRecord {
    const void* type;
    const void* base;
};
} // namespace

extern "C" void fn_0235e9b8(void* object) {
    TypeRecord record;

    fn_02118ee8(object);
    record.base = &data_10263910;
    record.type = &data_1008ee00;
    fn_030e9be0(object, static_cast<SubobjectOwner*>(object)->member_8c, &record.type);
}

extern "C" bool fn_0235ea60(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0235ea6c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0235ea78(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0235ea84(void* p) { return false; }

extern "C" bool fn_0235ea8c(void* p) { return false; }

extern "C" bool fn_0235ea94(void* p) { return true; }

extern "C" bool fn_0235ea9c(void* p) { return true; }

extern "C" bool fn_0235eaa4(void* p) { return false; }

extern "C" bool fn_0235eaac(void* p) { return false; }

extern "C" bool fn_0235eab4(void* p) { return true; }

extern "C" void* fn_0235eac0(void*, void*) { return 0; }

extern "C" int fn_0235eac8(const void*) { return 0; }

extern "C" bool fn_0235ead0(void* p) { return true; }

extern "C" void* fn_0235ead8(const void*) { return 0; }

extern "C" bool fn_0235eae0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0235eaf4(void*) {}

extern "C" void* fn_0235eaf8(const void*, unsigned int) { return 0; }

extern "C" bool fn_0235eb00(void*, const void*) { return true; }

#include "botw/teardown.h"
#include "botw/ghs_intrinsics.h"
#include "botw/buffered_safe_string.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02bb5ffc(void*, const void*);

extern "C" unsigned char data_101b6b00[];

extern "C" unsigned char data_101b6c88[];

extern "C" void* fn_02bb3eac(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(672);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02bb5ffc(storage, a);
    *(const void**)((char*)storage + 12) = data_101b6b00;
    *(const void**)((char*)storage + 20) = data_101b6c88;
    *(unsigned*)((char*)storage + 668) = 0;
    return storage;
}

extern "C" float fn_02bb5300(int value, void* object) {
    return *(float*)(*(char**)((char*)object + 24));
}

extern "C" unsigned char fn_02bb530c(void* p) {
    return *(unsigned char*)(*(char**)((char*)p + 668) + 0);
}

extern "C" unsigned data_1050e6cc;

extern "C" float data_1050e6d0;

extern "C" float data_1050e6d4;

extern "C" unsigned data_1050e6d8;

extern "C" const float data_101b6af8;

extern "C" const float data_101b6afc;

extern "C" void fn_02bb5318() {
    data_1050e6cc = 0;
    data_1050e6d0 = data_101b6af8;
    data_1050e6d4 = data_101b6afc;
    data_1050e6d8 = 0x8004efu;
}

extern "C" void fn_02bb5358(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

typedef void (*Fn)(void*);

extern "C" unsigned fn_02bb5420(void* p) {
    void* const* vt = *(void* const**)((char*)p + 4);
    ((Fn)vt[7])(p);
    return *(unsigned*)((char*)p + 0);
}

extern "C" const unsigned char data_10263910;

namespace {
struct Context {
    void* payload;
    const void* dispatch;
};
} // namespace

extern "C" void* fn_02bb545c(void* memory, void* payload) {
    __schedule_barrier();
    if (!memory) {
        memory = fn_0308e578(sizeof(Context));
        if (!memory)
            return memory;
    }
    Context* context = static_cast<Context*>(memory);
    context->payload = payload;
    context->dispatch = &data_10263910;
    return memory;
}

extern "C" void fn_02bb560c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_02bb56f4(BufferedSafeString* self, const SafeString* other) {
    int copyLength = -1;
    const SafeString& source = *other;
    char* destination = self->string;
    const char* text = safe_string_cstr(&source);
    if (destination != text) {
        if (copyLength < 0)
            copyLength = safe_string_length(&source);
        if (copyLength >= self->size)
            copyLength = self->size - 1;
        fn_0434bff8((int)destination, (int)text, copyLength, 0);
        destination[copyLength] = data_10263a00[0];
    }
    return self;
}

extern "C" void fn_02bb57c8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02bb57dc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_02bb58c4(BufferedSafeString* self, const SafeString* other) {
    int copyLength = -1;
    const SafeString& source = *other;
    char* destination = self->string;
    const char* text = safe_string_cstr(&source);
    if (destination != text) {
        if (copyLength < 0)
            copyLength = safe_string_length(&source);
        if (copyLength >= self->size)
            copyLength = self->size - 1;
        fn_0434bff8((int)destination, (int)text, copyLength, 0);
        destination[copyLength] = data_10263a00[0];
    }
    return self;
}

extern "C" void fn_02bb5998(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_02bb59ac(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_02bb59f0(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_02bb5a34(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02bb5a40(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02bb5a4c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02bb5a58(void*) { return false; }

extern "C" bool fn_02bb5a60(void*) { return false; }

extern "C" bool fn_02bb5a68(void* p) { return true; }

extern "C" bool fn_02bb5a70(void* p) { return false; }

extern "C" bool fn_02bb5a78(void*) { return true; }

extern "C" void fn_02bb5a80(void*) {}

extern "C" void* fn_02bb5a84(void*, void*) { return 0; }

extern "C" int fn_02bb5a8c(const void*) { return 0; }

extern "C" bool fn_02bb5a94(void*, void*, void*) { return true; }

extern "C" void* fn_02bb5a9c(const void*) { return 0; }

extern "C" bool fn_02bb5aa4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02bb5ab8(void*) {}

extern "C" void* fn_02bb5abc(const void*, unsigned int) { return 0; }

extern "C" bool fn_02bb5de4(void*, const void*) { return true; }

extern "C" bool fn_02bb5dec(void* p) { return true; }

extern "C" bool fn_02bb5df4(void* p) { return true; }

extern "C" bool fn_02bb5e00(void* p) { return true; }

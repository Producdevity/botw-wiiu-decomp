#include "botw/teardown.h"
#include "botw/ghs_intrinsics.h"
#include "botw/buffered_safe_string.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"

extern "C" bool fn_02bbb0cc(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02bb5ffc(void*, const void*);

extern "C" unsigned char data_101b7304[];

extern "C" unsigned char data_101b748c[];

extern "C" void* fn_02bbb0d4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(672);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02bb5ffc(storage, a);
    *(const void**)((char*)storage + 12) = data_101b7304;
    *(const void**)((char*)storage + 20) = data_101b748c;
    *(unsigned*)((char*)storage + 668) = 0;
    return storage;
}

extern "C" unsigned char fn_02bbcb40(void* p) {
    return *(unsigned char*)(*(char**)((char*)p + 668) + 0);
}

extern "C" unsigned data_1050e700;

extern "C" float data_1050e704;

extern "C" float data_1050e708;

extern "C" unsigned data_1050e70c;

extern "C" const float data_101b72fc;

extern "C" const float data_101b7300;

extern "C" void fn_02bbcb4c() {
    data_1050e700 = 0;
    data_1050e704 = data_101b72fc;
    data_1050e708 = data_101b7300;
    data_1050e70c = 0x8004efu;
}

extern "C" void fn_02bbcb8c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

typedef void (*Fn)(void*);

extern "C" unsigned fn_02bbcc54(void* p) {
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

extern "C" void* fn_02bbcc90(void* memory, void* payload) {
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

extern "C" void fn_02bbce40(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_02bbcf28(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_02bbcffc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02bbd010(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_02bbd0f8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_02bbd1cc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_02bbd1e0(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_02bbd224(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_02bbd268(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_02bbd2ac(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02bbd2b8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02bbd2c4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02bbd2d0(void*) { return false; }

extern "C" bool fn_02bbd2d8(void*) { return false; }

extern "C" bool fn_02bbd2e0(void* p) { return true; }

extern "C" bool fn_02bbd2e8(void* p) { return false; }

extern "C" bool fn_02bbd2f0(void*) { return true; }

extern "C" void fn_02bbd2f8(void*) {}

extern "C" void* fn_02bbd2fc(void*, void*) { return 0; }

extern "C" int fn_02bbd304(const void*) { return 0; }

extern "C" bool fn_02bbd30c(void*, void*, void*) { return true; }

extern "C" void* fn_02bbd314(const void*) { return 0; }

extern "C" bool fn_02bbd31c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02bbd330(void*) {}

extern "C" void* fn_02bbd334(const void*, unsigned int) { return 0; }

extern "C" bool fn_02bbd99c(void*, const void*) { return true; }

extern "C" bool fn_02bbd9a4(void* p) { return true; }

extern "C" bool fn_02bbd9ac(void* p) { return true; }

extern "C" bool fn_02bbd9b8(void* p) { return true; }

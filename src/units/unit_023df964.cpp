#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/virtual_callback_forwarding.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0226abcc(void*, const void*);

extern "C" unsigned char data_100a5518[];

extern "C" void* fn_023df3d0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(108);
        if (!storage)
            return storage;
    }
    fn_0226abcc(storage, arg);
    *(const void**)((char*)storage + 12) = data_100a5518;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023df434(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" bool fn_023df490(void*, void*) { return true; }

extern "C" void fn_023dfb8c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_023dfba0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_023dfc74(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_023dfecc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_023dfee0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023dfeec(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023dfef8(void*) { return false; }

extern "C" bool fn_023dff00(void*) { return false; }

extern "C" bool fn_023dff08(void* p) { return true; }

extern "C" bool fn_023dff10(void* p) { return false; }

extern "C" bool fn_023dff18(void* p) { return false; }

extern "C" bool fn_023dff20(void*) { return true; }

extern "C" void fn_023dff28(void*) {}

extern "C" void* fn_023dff2c(void*, void*) { return 0; }

extern "C" int fn_023dff34(const void*) { return 0; }

extern "C" bool fn_023dff3c(void*, void*, void*) { return true; }

extern "C" void* fn_023dff44(const void*) { return 0; }

extern "C" bool fn_023dff4c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023dff60(void*) {}

extern "C" void* fn_023dff64(const void*, unsigned int) { return 0; }

extern "C" bool fn_023dff6c(void*, const void*) { return true; }

extern "C" bool fn_023dff78(void* p) { return true; }

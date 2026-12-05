#include "botw/teardown.h"
#include "botw/ghs_intrinsics.h"
#include "botw/buffered_safe_string.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02139970(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_021399c4(void* p) { return true; }

extern "C" void fn_021399ec() {}

extern "C" void fn_0213b35c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" const unsigned char data_10263910;

namespace {
struct Context {
    void* payload;
    const void* dispatch;
};
} // namespace

extern "C" void* fn_0213b370(void* memory, void* payload) {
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

extern "C" bool fn_0213b3c0(const SafeString* self, const SafeString* other) {
    safe_string_assure_termination(self);
    if (safe_string_cstr(self) == safe_string_cstr(other))
        return true;
    for (int i = 0; i <= 0x80000; i++) {
        if (self->string[i] != other->string[i])
            return false;
        if (self->string[i] == (char)data_10263a00[0])
            return true;
    }
    return false;
}

extern "C" void fn_0200bfcc(int, int, int, int);

extern "C" int fn_0213b4a8(BufferedSafeString* self, const SafeString* source, int copyLength) {
    char* destination = self->string;
    const char* text = safe_string_cstr(source);
    if (destination == text)
        return 0;
    if (copyLength < 0)
        copyLength = safe_string_length(source);
    int size = self->size;
    if (copyLength >= size)
        copyLength = size - 1;
    fn_0200bfcc((int)destination, (int)text, copyLength, 0);
    destination[copyLength] = data_10263a00[0];
    return copyLength;
}

extern "C" void fn_0213b5b4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_0213b69c(BufferedSafeString* self, const SafeString* other) {
    int copyLength = -1;
    const SafeString& source = *other;
    char* destination = self->string;
    const char* text = safe_string_cstr(&source);
    if (destination != text) {
        if (copyLength < 0)
            copyLength = safe_string_length(&source);
        if (copyLength >= self->size)
            copyLength = self->size - 1;
        fn_0200bfcc((int)destination, (int)text, copyLength, 0);
        destination[copyLength] = data_10263a00[0];
    }
    return self;
}

extern "C" void fn_0213b770(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_0213b86c(BufferedSafeString* self, const SafeString* other) {
    int copyLength = -1;
    const SafeString& source = *other;
    char* destination = self->string;
    const char* text = safe_string_cstr(&source);
    if (destination != text) {
        if (copyLength < 0)
            copyLength = safe_string_length(&source);
        if (copyLength >= self->size)
            copyLength = self->size - 1;
        fn_0200bfcc((int)destination, (int)text, copyLength, 0);
        destination[copyLength] = data_10263a00[0];
    }
    return self;
}

extern "C" void fn_0213b940(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_0213b9c0(void* p, unsigned i) {
    char* base = *(char**)((char*)p + 4);
    if (i < *(unsigned*)((char*)p + 0))
        base += i * 4;
    return base;
}

extern "C" unsigned int fn_0213b9dc(const unsigned int* value) { return *value; }

extern "C" bool fn_0213ba0c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_0213ba50(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0213ba5c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0213ba68(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0213ba74(void* p) { return false; }

extern "C" bool fn_0213ba7c(void* p) { return false; }

extern "C" bool fn_0213ba84(void* p) { return true; }

extern "C" bool fn_0213ba8c(void* p) { return false; }

extern "C" bool fn_0213ba94(void* p) { return false; }

extern "C" bool fn_0213ba9c(void* p) { return true; }

extern "C" void* fn_0213baa8(void*, void*) { return 0; }

extern "C" int fn_0213bab0(const void*) { return 0; }

extern "C" bool fn_0213bab8(void* p) { return true; }

extern "C" void* fn_0213bac0(const void*) { return 0; }

extern "C" bool fn_0213bac8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0213badc(void*) {}

extern "C" void* fn_0213bae0(const void*, unsigned int) { return 0; }

extern "C" bool fn_0213be28(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487bbc, data_10487bc0, data_1002a7c0, Token,
                            data_10485ed4, data_10486d3c, data_1002a748, Token, data_10485ed0,
                            data_10486d38, data_1002a6d0);

extern "C" bool fn_0213bfd8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

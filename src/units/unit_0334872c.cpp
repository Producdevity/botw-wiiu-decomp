#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0333ffe0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_0333fff4(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_033400c8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03340320(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_033404a4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_033404b8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0334052c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03340570(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_033405f8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_033406cc(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_033407b4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_033407c8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_0334087c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03340950(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03340a24(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_03340a38(void* p) { return true; }

extern "C" bool fn_03340a44(void* p) { return true; }

extern "C" bool fn_03340a6c(void* p) { return true; }

extern "C" void fn_03340aa0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03340ab4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_03341004(void* p) { return true; }

extern "C" int fn_03344560(void*, int);

extern "C" int fn_033445d8(void*, int);

namespace {
struct FlagToggleTarget {
    char unknown_0[0x184];
    unsigned char flag;
};
} // namespace

extern "C" void fn_03344a50(void* object, int value) {
    if (static_cast<FlagToggleTarget*>(object)->flag != 0 && fn_03344560(object, value) == 0) {
        static_cast<FlagToggleTarget*>(object)->flag = 0;
        return;
    }
    if (fn_033445d8(object, value) != 0) {
        static_cast<FlagToggleTarget*>(object)->flag = 1;
    }
}

extern "C" unsigned data_1054e02c;

extern "C" float data_1054e030;

extern "C" float data_1054e034;

extern "C" unsigned data_1054e038;

extern "C" const float data_102b4584;

extern "C" const float data_102b4588;

extern "C" void fn_0334872c() {
    data_1054e02c = 0;
    data_1054e030 = data_102b4584;
    data_1054e034 = data_102b4588;
    data_1054e038 = 0x8004efu;
}

extern "C" bool fn_0334876c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_033487b0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_033487bc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_033487c8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_033487d4(void* p) { return false; }

extern "C" bool fn_033487dc(void* p) { return false; }

extern "C" bool fn_033487e4(void* p) { return true; }

extern "C" bool fn_033487ec(void* p) { return false; }

extern "C" bool fn_033487f4(void* p) { return false; }

extern "C" bool fn_033487fc(void* p) { return true; }

extern "C" void* fn_03348808(void*, void*) { return 0; }

extern "C" int fn_03348810(const void*) { return 0; }

extern "C" bool fn_03348818(void* p) { return true; }

extern "C" void* fn_03348820(const void*) { return 0; }

extern "C" bool fn_03348828(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0334883c(void*) {}

extern "C" void* fn_03348840(const void*, unsigned int) { return 0; }

extern "C" bool fn_033489d8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048fe40, data_1049325c, data_102b401c, Token,
                            data_10485ed4, data_10486d3c, data_102b400c, Token, data_10485ed0,
                            data_10486d38, data_102b3ffc);

extern "C" bool fn_033489e0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

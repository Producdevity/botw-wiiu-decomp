#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"

extern "C" void fn_035bc484(void*, void*, void*) {}

extern "C" void fn_035bc488(void*, void*, void*) {}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_035bc4dc(void* context) {
    if (!context)
        context = fn_0308e578(8);
    return context;
}

extern "C" void* fn_035bc578(void* storage) {
    if (!storage)
        return fn_0308e578(12);
    return storage;
}

extern "C" bool fn_035bc624(void* object, int value) {
    unsigned char* field = (unsigned char*)((char*)object + 0);
    int bits = *field & value;
    return bits != 0;
}

extern "C" bool fn_035bc638(unsigned char* flags, unsigned mask) { return (*flags & mask) == mask; }

extern "C" bool fn_035bc694(void* p, unsigned i) {
    unsigned short bit = 1u << i;
    unsigned short v = *(unsigned short*)p;
    return (v & bit) != 0;
}

extern "C" unsigned* fn_035bc6d4(unsigned* context, unsigned value1) {
    if (!context)
        context = static_cast<unsigned*>(fn_0308e578(4));
    if (context) {
        context[0] = value1;
    }
    return context;
}

namespace {
struct InferredObject {
    unsigned int value;
};
} // namespace

extern "C" void fn_035bc718(InferredObject* object, unsigned int bits) {
    object->value = static_cast<unsigned int>(object->value | bits);
}

extern "C" bool fn_035bc728(void* object, int value) {
    int* field = (int*)((char*)object + 0);
    int bits = *field & value;
    return bits != 0;
}

extern "C" unsigned char* fn_035bc76c(unsigned char* object) { return object + 12; }

extern "C" void* fn_035bc7dc(void* context) {
    if (!context)
        context = fn_0308e578(48);
    return context;
}

extern "C" void fn_035bc988(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_035bc99c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_035bcb60(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_035bcc34(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" int fn_035bd028(int value, int index) { return value + (index * 24); }

extern "C" int fn_035bd034(int value, int index) { return value + (index * 1128); }

extern "C" unsigned fn_035bd040(void* p) { return *(unsigned*)((char*)p + 4); }

extern "C" float data_102e94d8;

extern "C" float data_102e95ec;

namespace {
struct FlagsMaskGate {
    unsigned char unknown_0[8];
    int flags;
};
} // namespace

extern "C" float fn_035bd048(void* self) {
    if (static_cast<FlagsMaskGate*>(self)->flags & 0x220) {
        return data_102e95ec;
    }
    return data_102e94d8;
}

extern "C" unsigned fn_035bd06c(void* p) { return *(unsigned*)((char*)p + 4); }

namespace {
struct Counters {
    int first;
    int second;
};
} // namespace

extern "C" void fn_035bd9bc(void* object, unsigned int kind) {
    Counters* counters = (Counters*)object;
    switch (kind) {
    case 1:
        counters->first++;
        return;
    case 2:
        counters->second++;
        return;
    }
}

// Observed behavior: read a 32-bit word. Original type and symbol names are unknown.
extern "C" unsigned fn_035be6a4(const unsigned* value) { return *value; }

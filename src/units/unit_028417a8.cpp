#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_027fe828(void* object, unsigned flags);

extern "C" void fn_02840c64(void* object, unsigned flags) {
    teardown::destroy<fn_027fe828, 0, 0>(object, flags);
}

extern "C" unsigned char data_101437a4[];

extern "C" unsigned char data_101437b8[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_027fea3c(void*);

extern "C" void fn_030ea164(void*, void*, void*);

extern "C" void fn_030ea23c(void*, void*, void*);

extern "C" void fn_0284172c(void* self) {
    SafeString key;
    if (true) {
        fn_027fea3c(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101437a4;
        fn_030ea164(self, (char*)self + 36, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101437b8;
    }
    fn_030ea23c(self, (char*)self + 40, &key);
}

extern "C" unsigned data_104e9274;

extern "C" float data_104e9278;

extern "C" float data_104e927c;

extern "C" unsigned data_104e9280;

extern "C" const float data_101437d0;

extern "C" const float data_101437d4;

extern "C" void fn_028417a8() {
    data_104e9274 = 0;
    data_104e9278 = data_101437d0;
    data_104e927c = data_101437d4;
    data_104e9280 = 0x8004efu;
}

extern "C" void fn_028417e8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_028417fc(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_028418d0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_028419a4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_028419b8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_028419c4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_028419d0(void*) { return false; }

extern "C" bool fn_028419d8(void*) { return false; }

extern "C" bool fn_028419e0(void* p) { return true; }

extern "C" bool fn_028419e8(void* p) { return false; }

extern "C" bool fn_028419f0(void* p) { return false; }

extern "C" bool fn_028419f8(void*) { return true; }

extern "C" void fn_02841a00(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02841a10(const void* object) {
    return static_cast<const PointerArrayCount*>(object)->count;
}

namespace {
struct PointerArray {
    unsigned int count;
    void* const* entries;
    bool contains(unsigned int index) const {
        return static_cast<unsigned int>(index) < static_cast<unsigned int>(count);
    }
};

struct ObjectFields {
    unsigned char unknown_0[24];
    PointerArray array;
};
} // namespace

extern "C" void* fn_02841a18(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02841a38(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02841a40(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048d5c0, data_1048d5c4, data_101436ec, Pointer,
                            data_1048d0d8, data_1048d0dc, data_101436dc, Pointer, data_10485ed8,
                            data_10486e88, data_101436cc, Pointer, data_10485ed0, data_10486d38,
                            data_101436bc);

extern "C" bool fn_02841a4c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

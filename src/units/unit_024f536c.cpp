#include "botw/safe_string.h"
#include "botw/buffered_safe_string.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned char data_100cedd8[];

extern "C" unsigned char data_100cede4[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_024f6a10(void*);

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" void fn_024f3ef0(void* self) {
    SafeString key;
    if (true) {
        fn_024f6a10(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100cedd8;
        fn_030e9b44(self, (char*)self + 436, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100cede4;
    }
    fn_030e9b44(self, (char*)self + 440, &key);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_024f569c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_024f5770(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_024f5784(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_024f5790(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_024f579c(void* p) { return false; }

extern "C" bool fn_024f57a4(void* p) { return false; }

extern "C" bool fn_024f57ac(void* p) { return true; }

extern "C" bool fn_024f57b4(void* p) { return false; }

extern "C" bool fn_024f57bc(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_024f57d4(const void* object) {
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

extern "C" void* fn_024f57dc(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_024f57fc(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_024f5804(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" void* fn_024f5810(void* p) { return (char*)p + 16; }

extern "C" void* fn_024f5818(void* p) { return (char*)p + 16; }

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_0308e6d0(void* memory);

extern "C" void fn_024f5820(void* object, unsigned flags) {
    if (object) {
        unsigned char* bytes = static_cast<unsigned char*>(object);
        void* second = bytes + 16;
        fn_0378da14(bytes + 28);
        fn_0378da14(second);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048b458, data_1048b45c, data_100cecb8, Pointer,
                            data_1048b438, data_1048b43c, data_100cec78, Pointer, data_104892c8,
                            data_1048b1fc, data_100cec18, Token, data_10485ed8, data_10486e88,
                            data_100cec08, Token, data_10485ed0, data_10486d38, data_100ceb90);

extern "C" bool fn_024f59ec(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

#include "botw/teardown.h"
#include "botw/safe_string.h"

extern "C" void fn_0250cb68(void* object, unsigned flags);

extern "C" void fn_0280e858(void* object, unsigned flags) {
    teardown::destroy<fn_0250cb68, 0, 0>(object, flags);
}

extern "C" unsigned char data_1013bf14[];

extern "C" unsigned char data_1013bf20[];

extern "C" unsigned char data_1013bf3c[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_0250cc00(void*);

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" bool fn_030e9b44(const void*, void*, const void*);

extern "C" void fn_0280eab8(void* self) {
    SafeString key;
    if (true) {
        if (true) {
            fn_0250cc00(self);
            key.vtable = &data_10263910;
            key.string = (const char*)data_1013bf14;
            fn_030e9be0(self, (char*)self + 52, &key);
            key.vtable = &data_10263910;
            key.string = (const char*)data_1013bf20;
        }
        fn_030e9b44(self, (char*)self + 56, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1013bf14;
        key.string = (const char*)data_1013bf3c;
    }
    fn_030e9b44(self, (char*)self + 60, &key);
}

extern "C" bool fn_0280ec3c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0280ec48(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0280ec54(void* p) { return false; }

extern "C" bool fn_0280ec5c(void* p) { return false; }

extern "C" bool fn_0280ec64(void* p) { return true; }

extern "C" bool fn_0280ec6c(void* p) { return false; }

extern "C" bool fn_0280ec74(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0280ec8c(const void* object) {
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

extern "C" void* fn_0280ec94(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0280ecb4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0280ecbc(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

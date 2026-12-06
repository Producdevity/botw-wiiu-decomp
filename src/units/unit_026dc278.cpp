#include "botw/runtime_type_chain.h"

extern "C" void fn_026dbba8(void* object) {
    *(int*)((char*)object + 88) = 0;
    *(unsigned char*)((char*)object + 100) = 0;
}

typedef int s32;

extern "C" void fn_0339bd18(void*, void*);

extern "C" void fn_0339bd38(void*, void*);

extern "C" void fn_037b8284(void*, const void*, void*);

extern "C" s32 data_101154d8;

namespace {
struct Listener {
    void* owner;
    unsigned char unknown_4[0x40];
    unsigned char first[8];
    unsigned char second[8];
};
} // namespace

extern "C" void fn_026dc18c(void** object) {
    Listener* listener = (Listener*)object;
    void* owner = listener->owner;

    fn_0339bd18(owner, listener->first);
    fn_0339bd38(owner, listener->second);
    fn_037b8284(object, &data_101154d8, 0);
}

extern "C" bool fn_026dc2cc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_026dc2d8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_026dc2e4(void* p) { return false; }

extern "C" bool fn_026dc2ec(void* p) { return false; }

extern "C" bool fn_026dc2f4(void* p) { return true; }

extern "C" bool fn_026dc2fc(void* p) { return false; }

extern "C" bool fn_026dc304(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_026dc31c(const void* object) {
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

extern "C" void* fn_026dc324(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_026dc344(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026dc34c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048b21c, data_1048b220, data_10115428, Pointer,
                            data_1048b214, data_1048b218, data_10115418, Pointer, data_10485ed8,
                            data_10486e88, data_10115408, Pointer, data_10485ed0, data_10486d38,
                            data_101153f8);

extern "C" bool fn_026dc358(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

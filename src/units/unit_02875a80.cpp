#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned char data_1014b3bc[];

extern "C" unsigned char data_1014b3b4[];

extern "C" const unsigned char data_10263910;

struct HeroSoulGiftRoot;

extern "C" void fn_026a82cc(HeroSoulGiftRoot*);

extern "C" bool fn_030e9aa8(const void* action, void* value, const void* key);

extern "C" void fn_030e9c7c(void*, void*, void*);

extern "C" void fn_0287581c(void* self) {
    SafeString key;
    if (true) {
        fn_026a82cc((HeroSoulGiftRoot*)self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1014b3bc;
        fn_030e9aa8(self, (char*)self + 100, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1014b3b4;
    }
    fn_030e9c7c(self, (char*)self + 108, &key);
}

extern "C" bool fn_02875ca8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02875cb4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02875cc0(void* p) { return false; }

extern "C" bool fn_02875cc8(void* p) { return false; }

extern "C" bool fn_02875cd0(void* p) { return true; }

extern "C" bool fn_02875cd8(void* p) { return false; }

extern "C" bool fn_02875ce0(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02875cf8(const void* object) {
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

extern "C" void* fn_02875d00(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02875d20(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02875d28(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048d7e0, data_1048d7e4, data_1014b394, Pointer,
                            data_1048c1b0, data_1048c1b4, data_1014b374, Pointer, data_10485ed8,
                            data_10486e88, data_1014b364, Pointer, data_10485ed0, data_10486d38,
                            data_1014b354);

extern "C" bool fn_02875d34(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

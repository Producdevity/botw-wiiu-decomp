#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" int fn_027846f4(void* object, void* other) {
    *(float*)other = *(float*)(*(char**)((char*)object + 640));
    return 1;
}

extern "C" void fn_027808c0(void* object, unsigned flags);

extern "C" void fn_02784798(void* object, unsigned flags) {
    teardown::destroy<fn_027808c0, 0, 0>(object, flags);
}

extern "C" unsigned char data_1012bf7c[];

extern "C" unsigned char data_1012bf88[];

extern "C" unsigned char data_1012bf98[];

extern "C" unsigned char data_1012bf6c[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_02780ac4(void*);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

struct Fn02785490Self {
    unsigned char unknown_0[620];
    void* params[4];
};

extern "C" void fn_02785490(Fn02785490Self* self) {
    SafeString key;
    SafeString* k = &key;
    fn_02780ac4(self);
    key.vtable = &data_10263910;
    key.string = (const char*)data_1012bf7c;
    if (true) {
        fn_030e9be0(self, &self->params[0], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1012bf88;
    }
    if (true) {
        fn_030e9be0(self, &self->params[1], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1012bf98;
    }
    if (true) {
        fn_030e9be0(self, &self->params[2], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1012bf6c;
    }
    fn_030e9d18(self, &self->params[3], k);
}

extern "C" bool fn_0278574c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02785758(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02785764(void* p) { return false; }

extern "C" bool fn_0278576c(void* p) { return false; }

extern "C" bool fn_02785774(void* p) { return true; }

extern "C" bool fn_0278577c(void* p) { return false; }

extern "C" bool fn_02785784(void* p) { return false; }

extern "C" bool fn_0278578c(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_027857a4(const void* object) {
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

extern "C" void* fn_027857ac(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_027857cc(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_027857d4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" unsigned fn_027857e0(void* p) { return *(unsigned*)((char*)p + 600); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048cdac, data_1048cda8, data_1012bf0c, Pointer,
                            data_1048b82c, data_1048b828, data_1012befc, Pointer, data_10485ed8,
                            data_10486e88, data_1012beec, Pointer, data_10485ed0, data_10486d38,
                            data_1012bedc);

extern "C" bool fn_027857e8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

#include "botw/ghs_intrinsics.h"
#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_029a451c(void* p) { return (char*)p + 16; }

extern "C" void* fn_029a4524(void* p) { return (char*)p + 16; }

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_0378da14(void* handle);

namespace {
inline void destroy(void* object, int flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_0378da14((char*)object + 0x10);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_029a452c(void* object, unsigned flags) { destroy(object, flags); }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02532798(void*, const void*);

extern "C" unsigned char data_101777e4[];

extern "C" void* fn_029a457c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02532798(storage, a);
    *(const void**)((char*)storage + 12) = data_101777e4;
    *(unsigned*)((char*)storage + 32) = 0;
    return storage;
}

extern "C" void fn_025327fc(void* object, unsigned flags);

extern "C" void fn_029a45e8(void* object, unsigned flags) {
    teardown::destroy<fn_025327fc, 0, 0>(object, flags);
}

extern "C" void fn_025329c8(void*);

extern "C" void fn_030e9ff4(void*, void*, const SafeString*);

extern "C" const unsigned char data_10263910;

extern "C" int data_101777d0;

struct Fn029a46ccSelf {
    char padding_0[0x20];
    char member_20[1];
};

extern "C" void fn_029a46cc(Fn029a46ccSelf* object) {
    SafeString key;

    fn_025329c8(object);
    key.vtable = &data_10263910;
    key.string = (const char*)&data_101777d0;
    fn_030e9ff4(object, object->member_20, &key);
}

extern "C" unsigned data_104f5c14;

extern "C" float data_104f5c18;

extern "C" float data_104f5c1c;

extern "C" unsigned data_104f5c20;

extern "C" const float data_101777dc;

extern "C" const float data_101777e0;

extern "C" void fn_029a4720() {
    data_104f5c14 = 0;
    data_104f5c18 = data_101777dc;
    data_104f5c1c = data_101777e0;
    data_104f5c20 = 0x8004efu;
}

extern "C" bool fn_029a4760(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_029a476c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_029a4778(void*) { return false; }

extern "C" bool fn_029a4780(void*) { return false; }

extern "C" bool fn_029a4788(void* p) { return true; }

extern "C" bool fn_029a4790(void* p) { return false; }

extern "C" bool fn_029a4798(void* p) { return false; }

extern "C" bool fn_029a47a0(void*) { return true; }

extern "C" void fn_029a47a8(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_029a47b8(const void* object) {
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
    unsigned char storage[24];
    PointerArray array;
};
} // namespace

extern "C" void* fn_029a47c0(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_029a47e0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_029a47e8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048e3b0, data_1048e3b4, data_10177798, Pointer,
                            data_1048b714, data_1048b718, data_10177788, Pointer, data_10485ed8,
                            data_10486e88, data_10177778, Pointer, data_10485ed0, data_10486d38,
                            data_10177768);

extern "C" bool fn_029a47f4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0297c13c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0297ba94(void*, const void*);

extern "C" unsigned char data_10173148[];

extern "C" void* fn_0297c190(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_0297ba94(storage, arg);
    *(const void**)((char*)storage + 12) = data_10173148;
    return storage;
}

extern "C" void fn_0297c1f4(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" void fn_0297be28(void*);

extern "C" void fn_0339a080(void*);

extern "C" int fn_0339a0d0(void*);

extern "C" int fn_0339a0e0(void*);

extern "C" void fn_0297c290(void** holder) {
    fn_0297be28(holder);
    void* target = *holder;

    if (fn_0339a0e0(target) == 0 || fn_0339a0d0(target) != 0) {
        fn_0339a080(target);
    }
}

extern "C" unsigned data_104f4314;

extern "C" float data_104f4318;

extern "C" float data_104f431c;

extern "C" unsigned data_104f4320;

extern "C" const float data_10173140;

extern "C" const float data_10173144;

extern "C" void fn_0297c2e8() {
    data_104f4314 = 0;
    data_104f4318 = data_10173140;
    data_104f431c = data_10173144;
    data_104f4320 = 0x8004efu;
}

extern "C" bool fn_0297c328(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0297c334(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0297c340(void*) { return false; }

extern "C" bool fn_0297c348(void*) { return false; }

extern "C" bool fn_0297c350(void* p) { return true; }

extern "C" bool fn_0297c358(void* p) { return false; }

extern "C" bool fn_0297c360(void*) { return true; }

extern "C" void fn_0297c368(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0297c378(const void* object) {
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

extern "C" void* fn_0297c380(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0297c3a0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0297c3a8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048e2d8, data_1048e2dc, data_10173130, Pointer,
                            data_1048e2d0, data_1048e2d4, data_10173120, Pointer, data_10485ed8,
                            data_10486e88, data_10173110, Pointer, data_10485ed0, data_10486d38,
                            data_10173100);

extern "C" bool fn_0297c3b4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

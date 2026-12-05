#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_026b2d94(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0253b034(void*, const void*);

extern "C" unsigned char data_1010f3d8[];

extern "C" void* fn_026b2de8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(48);
        if (!storage)
            return storage;
    }
    fn_0253b034(storage, arg);
    *(const void**)((char*)storage + 12) = data_1010f3d8;
    return storage;
}

extern "C" void fn_0253b0c4(void* object, unsigned flags);

extern "C" void fn_026b2e4c(void* object, unsigned flags) {
    teardown::destroy<fn_0253b0c4, 0, 0>(object, flags);
}

extern "C" unsigned data_104de134;

extern "C" float data_104de138;

extern "C" float data_104de13c;

extern "C" unsigned data_104de140;

extern "C" const float data_1010f3d0;

extern "C" const float data_1010f3d4;

extern "C" void fn_026b2f34() {
    data_104de134 = 0;
    data_104de138 = data_1010f3d0;
    data_104de13c = data_1010f3d4;
    data_104de140 = 0x8004efu;
}

extern "C" bool fn_026b2f74(void*) { return false; }

extern "C" bool fn_026b2f7c(void*) { return false; }

extern "C" bool fn_026b2f84(void* p) { return true; }

extern "C" bool fn_026b2f8c(void* p) { return false; }

extern "C" bool fn_026b2f94(void* p) { return false; }

extern "C" bool fn_026b2f9c(void*) { return true; }

extern "C" void fn_026b2fa4(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_026b2fb4(const void* object) {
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

extern "C" void* fn_026b2fbc(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_026b2fdc(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026b2fe4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048c5b0, data_1048c5b4, data_1010f3bc, Pointer,
                            data_1048b780, data_1048b784, data_1010f3ac, Pointer, data_10485ed8,
                            data_10486e88, data_1010f39c, Pointer, data_10485ed0, data_10486d38,
                            data_1010f38c);

extern "C" bool fn_026b30d0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

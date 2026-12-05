#include "botw/ghs_intrinsics.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_026cafd4(const unsigned char*) { return false; }

extern "C" unsigned char data_101129ec[];

extern "C" void* fn_037b7cf0(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_026cafdc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(72);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_101129ec;
    *(unsigned char*)((char*)storage + 32) = 0;
    *(unsigned*)((char*)storage + 36) = 0;
    *(unsigned*)((char*)storage + 40) = 0;
    *(unsigned*)((char*)storage + 44) = 0;
    *(unsigned*)((char*)storage + 48) = 0;
    *(unsigned*)((char*)storage + 52) = 0;
    *(unsigned*)((char*)storage + 56) = 0;
    *(unsigned*)((char*)storage + 60) = 0;
    *(unsigned*)((char*)storage + 64) = 0;
    *(unsigned*)((char*)storage + 68) = 0;
    return storage;
}

extern "C" void fn_026cb06c(void*);

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_026cb0dc(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        (*(const void**)((char*)object + 12)) = data_101129ec;
        fn_026cb06c(object);
        fn_037b7d90(object, 0);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" bool fn_026cbb50(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_026cbb5c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_026cbb68(void*) { return false; }

extern "C" bool fn_026cbb70(void*) { return false; }

extern "C" bool fn_026cbb78(void* p) { return true; }

extern "C" bool fn_026cbb80(void* p) { return false; }

extern "C" bool fn_026cbb88(void* p) { return false; }

extern "C" bool fn_026cbb90(void*) { return true; }

extern "C" void fn_026cbb98(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_026cbba8(const void* object) {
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

extern "C" void* fn_026cbbb0(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_026cbbd0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026cbbd8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c694, data_1048c698, data_10112924, Token,
                            data_10485ed8, data_10486e88, data_10112914, Token, data_10485ed0,
                            data_10486d38, data_10112904);

extern "C" bool fn_026cbbe4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

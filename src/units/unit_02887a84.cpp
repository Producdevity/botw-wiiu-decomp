#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_025a0360(void*, const void*);

extern "C" unsigned char data_1014da68[];

extern "C" void* fn_02887954(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(60);
        if (!storage)
            return storage;
    }
    fn_025a0360(storage, arg);
    *(const void**)((char*)storage + 12) = data_1014da68;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_028879b8(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02887a0c(void*, void*) { return true; }

extern "C" unsigned data_104eb9f8;

extern "C" float data_104eb9fc;

extern "C" float data_104eba00;

extern "C" unsigned data_104eba04;

extern "C" const float data_1014da60;

extern "C" const float data_1014da64;

extern "C" void fn_02887a84() {
    data_104eb9f8 = 0;
    data_104eb9fc = data_1014da60;
    data_104eba00 = data_1014da64;
    data_104eba04 = 0x8004efu;
}

extern "C" bool fn_02887ac4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02887ad0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02887adc(void*) { return false; }

extern "C" bool fn_02887ae4(void*) { return false; }

extern "C" bool fn_02887aec(void* p) { return true; }

extern "C" bool fn_02887af4(void* p) { return false; }

extern "C" bool fn_02887afc(void* p) { return false; }

extern "C" bool fn_02887b04(void*) { return true; }

extern "C" void fn_02887b0c(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02887b1c(const void* object) {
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

extern "C" void* fn_02887b24(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02887b44(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02887b4c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_02887b58(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048d868, data_1048d86c, data_1014da50, Pointer,
                            data_1048b1d4, data_1048b1d8, data_1014da40, Pointer, data_10485ed8,
                            data_10486e88, data_1014da30, Pointer, data_10485ed0, data_10486d38,
                            data_1014da20);

extern "C" bool fn_02887b60(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

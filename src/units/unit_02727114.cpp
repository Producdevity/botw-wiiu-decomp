#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" int fn_02725e44(void* p) { return 10; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_1011e154[];

extern "C" void* fn_02725e4c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(40);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_1011e154;
    *(unsigned*)((char*)storage + 32) = 0;
    *(unsigned*)((char*)storage + 36) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02725ebc(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02725f10(void*, void*) { return true; }

extern "C" void fn_02726300(void*) {}

extern "C" bool fn_02726570(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_027265b4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_027265f8(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_0272676c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02726778(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02726784(void*) { return false; }

extern "C" bool fn_0272678c(void*) { return false; }

extern "C" bool fn_02726794(void* p) { return true; }

extern "C" bool fn_0272679c(void* p) { return false; }

extern "C" bool fn_027267a4(void* p) { return false; }

extern "C" bool fn_027267ac(void*) { return true; }

extern "C" void fn_027267b4(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02726c30(const void* object) {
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

extern "C" void* fn_02726c38(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02726c58(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02726c60(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c8f4, data_1048c8f8, data_1011e0d0, Token,
                            data_10485ed8, data_10486e88, data_1011e0c0, Token, data_10485ed0,
                            data_10486d38, data_1011e0b0);

extern "C" bool fn_02726c6c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_0308e6d0(void* memory);

struct DualInterfaceObject;

extern "C" void fn_039883bc(DualInterfaceObject* object, unsigned flags);

extern "C" void fn_02726db8(void* object, unsigned flags) {
    unsigned char* bytes = static_cast<unsigned char*>(object);
    if (object) {
        fn_0378da14(bytes + 148);
        void* handle = bytes + 36;
        fn_039883bc(reinterpret_cast<DualInterfaceObject*>(bytes + 64), 2);
        fn_0378da14(handle);
        fn_037b7d90(object, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" bool fn_02726e34(void* p) { return true; }

extern "C" unsigned data_104e1744;

extern "C" float data_104e1748;

extern "C" float data_104e174c;

extern "C" unsigned data_104e1750;

extern "C" const float data_1011e2cc;

extern "C" const float data_1011e2d0;

extern "C" void fn_02727114() {
    data_104e1744 = 0;
    data_104e1748 = data_1011e2cc;
    data_104e174c = data_1011e2d0;
    data_104e1750 = 0x8004efu;
}

extern "C" bool fn_02727154(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02727160(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0272716c(void* p) { return false; }

extern "C" bool fn_02727174(void* p) { return false; }

extern "C" bool fn_0272717c(void* p) { return true; }

extern "C" bool fn_02727184(void* p) { return false; }

extern "C" bool fn_0272718c(void* p) { return false; }

extern "C" bool fn_02727194(void* p) { return true; }

extern "C" int fn_027271ac(const void* object) {
    return static_cast<const PointerArrayCount*>(object)->count;
}

extern "C" void* fn_027271b4(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_027271d4(void*, const void*) { return false; }

extern "C" void fn_027271dc(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

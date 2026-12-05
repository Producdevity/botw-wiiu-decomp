#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_0308e6d0(void* memory);

struct DualInterfaceObject;

extern "C" void fn_039883bc(DualInterfaceObject* object, unsigned flags);

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0275d1f4(void* object, unsigned flags) {
    if (object) {
        unsigned char* bytes = static_cast<unsigned char*>(object);
        void* handle = bytes + 0x20;
        fn_039883bc(reinterpret_cast<DualInterfaceObject*>(bytes + 0x3c), 2);
        fn_0378da14(handle);
        fn_037b7d90(object, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_101261fc[];

extern "C" void* fn_0275d268(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_101261fc;
    return storage;
}

extern "C" void fn_0275d2cc(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_0275d320(void*, void*) { return true; }

extern "C" void fn_0275dbbc(void*) {}

extern "C" bool fn_0275dbc4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0275dbd0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0275dbdc(void*) { return false; }

extern "C" bool fn_0275dbe4(void*) { return false; }

extern "C" bool fn_0275dbec(void* p) { return true; }

extern "C" bool fn_0275dbf4(void* p) { return false; }

extern "C" bool fn_0275dbfc(void* p) { return false; }

extern "C" bool fn_0275dc04(void*) { return true; }

extern "C" void fn_0275dc0c(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0275dc1c(const void* object) {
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

extern "C" void* fn_0275dc24(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0275dc44(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0275dc4c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048cbf0, data_1048cbf4, data_1012615c, Token,
                            data_10485ed8, data_10486e88, data_1012614c, Token, data_10485ed0,
                            data_10486d38, data_1012613c);

extern "C" bool fn_0275dc58(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

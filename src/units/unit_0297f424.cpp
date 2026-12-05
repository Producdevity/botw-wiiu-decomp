#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0297e548(void* p) { return true; }

extern "C" float fn_0297e550(void* p) { return *(float*)(*(char**)((char*)p + 40) + 0); }

extern "C" float fn_0297e55c(void* p) { return *(float*)(*(char**)((char*)p + 44) + 0); }

extern "C" unsigned char fn_0297e568(void* p) { return *((unsigned char*)p + 149); }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_10173928[];

extern "C" void* fn_0297e570(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(44);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_10173928;
    *(unsigned*)((char*)storage + 32) = 0;
    *(unsigned*)((char*)storage + 36) = 0;
    *(unsigned char*)((char*)storage + 40) = 0;
    *(unsigned char*)((char*)storage + 41) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0297e5e8(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_0297e63c(void*, void*) { return true; }

extern "C" unsigned char data_101738ac[];

extern "C" unsigned char data_101738b8[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" void fn_0297f1b8(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_101738ac;
        fn_030e9be0(self, (char*)self + 32, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101738b8;
    }
    fn_030e9d18(self, (char*)self + 36, &key);
}

extern "C" bool fn_0297f64c(void*) { return false; }

extern "C" bool fn_0297f654(void*) { return false; }

extern "C" bool fn_0297f65c(void* p) { return true; }

extern "C" bool fn_0297f664(void* p) { return false; }

extern "C" bool fn_0297f66c(void* p) { return false; }

extern "C" bool fn_0297f674(void*) { return true; }

extern "C" void fn_0297f67c(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0297f68c(const void* object) {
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

extern "C" void* fn_0297f694(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0297f6b4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0297f6bc(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048e2e0, data_1048e2e4, data_10173738, Token,
                            data_10485ed8, data_10486e88, data_10173728, Token, data_10485ed0,
                            data_10486d38, data_10173718);

extern "C" bool fn_0297f6c8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

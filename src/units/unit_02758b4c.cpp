#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_10125354[];

extern "C" void* fn_02758940(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_10125354;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_027589a4(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_027589f8(void*, void*) { return true; }

extern "C" void fn_037b8284(void*, const void*, void*);

extern "C" int data_10125324;

extern "C" int data_1012532c;

namespace {
struct VirtualObject {
    char unknown_0[0xE8];
    void* const* vtable;
};
struct Polymorphic {
    void* const* vtable;
};
} // namespace

extern "C" void fn_02758a00(void** object, void* context) {
    void* const* ownerTable;
    Polymorphic* component;

    ownerTable = ((VirtualObject*)*object)->vtable;
    component = ((Polymorphic * (*)(void*)) ownerTable[257])(*object);
    if ((component != 0) && (((int (*)())component->vtable[7])() != 0)) {
        fn_037b8284(object, &data_1012532c, context);
        return;
    }
    fn_037b8284(object, &data_10125324, context);
}

extern "C" void fn_02758b44(void*) {}

extern "C" unsigned data_104e2ab0;

extern "C" float data_104e2ab4;

extern "C" float data_104e2ab8;

extern "C" unsigned data_104e2abc;

extern "C" const float data_1012534c;

extern "C" const float data_10125350;

extern "C" void fn_02758b4c() {
    data_104e2ab0 = 0;
    data_104e2ab4 = data_1012534c;
    data_104e2ab8 = data_10125350;
    data_104e2abc = 0x8004efu;
}

extern "C" bool fn_02758b8c(void*) { return false; }

extern "C" bool fn_02758b94(void*) { return false; }

extern "C" bool fn_02758b9c(void* p) { return true; }

extern "C" bool fn_02758ba4(void* p) { return false; }

extern "C" bool fn_02758bac(void* p) { return false; }

extern "C" bool fn_02758bb4(void*) { return true; }

extern "C" void fn_02758bbc(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02758bcc(const void* object) {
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

extern "C" void* fn_02758bd4(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02758bf4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02758bfc(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048cbb8, data_1048cbbc, data_10125314, Token,
                            data_10485ed8, data_10486e88, data_10125304, Token, data_10485ed0,
                            data_10486d38, data_101252f4);

extern "C" bool fn_02758c08(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

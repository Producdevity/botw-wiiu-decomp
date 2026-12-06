#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02589ae8(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02589b3c(void* p) { return true; }

extern "C" void fn_02589b44() {}

extern "C" void fn_030ea03c(void*, void*, void*);

extern "C" unsigned char data_100e6374[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_02589d00(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_100e6374;
    }
    fn_030ea03c(self, (char*)self + 32, &key);
}

extern "C" bool fn_02589f04(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02589f10(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02589f1c(void* p) { return false; }

extern "C" bool fn_02589f24(void* p) { return false; }

extern "C" bool fn_02589f2c(void* p) { return true; }

extern "C" bool fn_02589f34(void* p) { return false; }

extern "C" bool fn_02589f3c(void* p) { return false; }

extern "C" bool fn_02589f44(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02589f5c(const void* object) {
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

extern "C" void* fn_02589f64(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02589f84(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02589f8c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048bb78, data_1048bb7c, data_100e6360, Token,
                            data_10485ed8, data_10486e88, data_100e6350, Token, data_10485ed0,
                            data_10486d38, data_100e6340);

extern "C" bool fn_02589f98(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" bool fn_0258a054(void* p) { return false; }

extern "C" bool fn_0258a05c(void* p) { return false; }

extern "C" bool fn_0258a064(void* p) { return false; }

extern "C" bool fn_0258a06c(void* p) { return false; }

extern "C" bool fn_0258a074(void* p) {
    return *(unsigned*)((char*)p + 44) == *(unsigned*)((char*)p + 40);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0258a4a0(void*, const void*);

extern "C" unsigned char data_100e6570[];

extern "C" void* fn_0258a098(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(44);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0258a4a0(storage, a);
    *(const void**)((char*)storage + 12) = data_100e6570;
    *(unsigned*)((char*)storage + 40) = 0;
    return storage;
}

extern "C" void fn_0258a104(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

namespace {
struct Object {
    char unknown_0[0x28];
    char* flag_28;
};
} // namespace

extern "C" int fn_0258a510(void);

extern "C" int fn_0258a158(void* self) {
    Object* object = (Object*)self;
    if (fn_0258a510() == 0) {
        return 0;
    }
    *object->flag_28 = 0;
    return 1;
}

extern "C" unsigned data_104d2a24;

extern "C" float data_104d2a28;

extern "C" float data_104d2a2c;

extern "C" unsigned data_104d2a30;

extern "C" const float data_100e6568;

extern "C" const float data_100e656c;

extern "C" void fn_0258a290() {
    data_104d2a24 = 0;
    data_104d2a28 = data_100e6568;
    data_104d2a2c = data_100e656c;
    data_104d2a30 = 0x8004efu;
}

extern "C" bool fn_0258a2d0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0258a2dc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0258a2e8(void*) { return false; }

extern "C" bool fn_0258a2f0(void*) { return false; }

extern "C" bool fn_0258a2f8(void* p) { return true; }

extern "C" bool fn_0258a300(void* p) { return false; }

extern "C" bool fn_0258a308(void* p) { return false; }

extern "C" bool fn_0258a310(void*) { return true; }

extern "C" void fn_0258a318(void*) {}

extern "C" int fn_0258a328(const void* object) {
    return static_cast<const PointerArrayCount*>(object)->count;
}

extern "C" void* fn_0258a330(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0258a350(void*, const void*) { return false; }

extern "C" void fn_0258a358(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

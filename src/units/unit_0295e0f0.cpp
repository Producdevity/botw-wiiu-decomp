#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_1016e064[];

extern "C" void* fn_0295dab4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(44);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_1016e064;
    *(unsigned*)((char*)storage + 32) = 0;
    *(unsigned*)((char*)storage + 36) = 0;
    *(unsigned char*)((char*)storage + 40) = 1;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0295db2c(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_0295db80(void*, void*) { return true; }

extern "C" void fn_0295e078(void*) {}

extern "C" unsigned char data_1016e044[];

extern "C" unsigned char data_1016e034[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_030ea03c(void*, void*, void*);

extern "C" void fn_0295e07c(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1016e044;
        fn_030ea03c(self, (char*)self + 32, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1016e034;
    }
    fn_030ea03c(self, (char*)self + 36, &key);
}

extern "C" bool fn_0295e144(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0295e150(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0295e15c(void*) { return false; }

extern "C" bool fn_0295e164(void*) { return false; }

extern "C" bool fn_0295e16c(void* p) { return true; }

extern "C" bool fn_0295e174(void* p) { return false; }

extern "C" bool fn_0295e17c(void* p) { return false; }

extern "C" bool fn_0295e184(void*) { return true; }

extern "C" void fn_0295e18c(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0295e19c(const void* object) {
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

extern "C" void* fn_0295e1a4(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0295e1c4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0295e1cc(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048e154, data_1048e150, data_1016e000, Token,
                            data_10485ed8, data_10486e88, data_1016dff0, Token, data_10485ed0,
                            data_10486d38, data_1016dfe0);

extern "C" bool fn_0295e1d8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

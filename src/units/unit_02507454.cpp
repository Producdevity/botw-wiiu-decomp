#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_100d22d4[];

extern "C" void* fn_025071b4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_100d22d4;
    *(unsigned*)((char*)storage + 32) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02507220(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02507274(void*, void*) { return true; }

extern "C" void fn_02507410(void*) {}

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" unsigned char data_100d22c4[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_02507414(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_100d22c4;
    }
    fn_030e9b44(self, (char*)self + 32, &key);
}

extern "C" bool fn_025074a8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_025074b4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_025074c0(void*) { return false; }

extern "C" bool fn_025074c8(void*) { return false; }

extern "C" bool fn_025074d0(void* p) { return true; }

extern "C" bool fn_025074d8(void* p) { return false; }

extern "C" bool fn_025074e0(void* p) { return false; }

extern "C" bool fn_025074e8(void*) { return true; }

extern "C" void fn_025074f0(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02507500(const void* object) {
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

extern "C" void* fn_02507508(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02507528(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02507530(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b548, data_1048b54c, data_100d229c, Token,
                            data_10485ed8, data_10486e88, data_100d228c, Token, data_10485ed0,
                            data_10486d38, data_100d227c);

extern "C" bool fn_0250753c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

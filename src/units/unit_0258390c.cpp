#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_100e5130[];

extern "C" void* fn_025834f8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(44);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_100e5130;
    *(unsigned*)((char*)storage + 32) = 0;
    *(unsigned*)((char*)storage + 36) = 0;
    *(unsigned char*)((char*)storage + 40) = 0;
    *(unsigned char*)((char*)storage + 41) = 0;
    return storage;
}

extern "C" bool fn_02583570(void*, void*) { return true; }

extern "C" void fn_02583894(void*) {}

extern "C" unsigned char data_100e5118[];

extern "C" unsigned char data_100e5110[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_030ea03c(void*, void*, void*);

extern "C" void fn_02583898(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_100e5118;
        fn_030ea03c(self, (char*)self + 32, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100e5110;
    }
    fn_030ea03c(self, (char*)self + 36, &key);
}

extern "C" bool fn_02583a58(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02583a64(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02583a70(void*) { return false; }

extern "C" bool fn_02583a78(void*) { return false; }

extern "C" bool fn_02583a80(void* p) { return true; }

extern "C" bool fn_02583a88(void* p) { return false; }

extern "C" bool fn_02583a90(void* p) { return false; }

extern "C" bool fn_02583a98(void*) { return true; }

extern "C" void fn_02583aa0(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02583ab0(const void* object) {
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

extern "C" void* fn_02583ab8(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02583ad8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02583ae0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048bb38, data_1048bb3c, data_100e50d8, Token,
                            data_10485ed8, data_10486e88, data_100e50c8, Token, data_10485ed0,
                            data_10486d38, data_100e50b8);

extern "C" bool fn_02583aec(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0258a8e4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_100e694c[];

extern "C" void* fn_0258a938(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(40);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_100e694c;
    *(unsigned*)((char*)storage + 32) = 0;
    *(unsigned char*)((char*)storage + 36) = 0;
    return storage;
}

extern "C" void fn_0258a9a8(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_0258a9fc(void*, void*) { return true; }

extern "C" void fn_0258acd8(void*) {}

extern "C" void fn_030ea03c(void*, void*, void*);

extern "C" unsigned char data_100e6934[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_0258acdc(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_100e6934;
    }
    fn_030ea03c(self, (char*)self + 32, &key);
}

extern "C" unsigned data_104d2a54;

extern "C" float data_104d2a58;

extern "C" float data_104d2a5c;

extern "C" unsigned data_104d2a60;

extern "C" const float data_100e6944;

extern "C" const float data_100e6948;

extern "C" void fn_0258ad1c() {
    data_104d2a54 = 0;
    data_104d2a58 = data_100e6944;
    data_104d2a5c = data_100e6948;
    data_104d2a60 = 0x8004efu;
}

extern "C" bool fn_0258ad5c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0258ad68(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0258ad74(void*) { return false; }

extern "C" bool fn_0258ad7c(void*) { return false; }

extern "C" bool fn_0258ad84(void* p) { return true; }

extern "C" bool fn_0258ad8c(void* p) { return false; }

extern "C" bool fn_0258ad94(void* p) { return false; }

extern "C" bool fn_0258ad9c(void*) { return true; }

extern "C" void fn_0258ada4(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0258adb4(const void* object) {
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

extern "C" void* fn_0258adbc(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0258addc(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0258ade4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048bbb0, data_1048bbb4, data_100e6850, Token,
                            data_10485ed8, data_10486e88, data_100e6840, Token, data_10485ed0,
                            data_10486d38, data_100e6830);

extern "C" bool fn_0258adf0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

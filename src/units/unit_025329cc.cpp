#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_100d7a48[];

extern "C" void* fn_02532798(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_100d7a48;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_025327fc(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02532850(void* p) { return true; }

extern "C" void fn_025329c8(void*) {}

extern "C" unsigned data_104cf72c;

extern "C" float data_104cf730;

extern "C" float data_104cf734;

extern "C" unsigned data_104cf738;

extern "C" const float data_100d7a40;

extern "C" const float data_100d7a44;

extern "C" void fn_025329cc() {
    data_104cf72c = 0;
    data_104cf730 = data_100d7a40;
    data_104cf734 = data_100d7a44;
    data_104cf738 = 0x8004efu;
}

extern "C" bool fn_02532a0c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02532a18(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02532a24(void*) { return false; }

extern "C" bool fn_02532a2c(void*) { return false; }

extern "C" bool fn_02532a34(void* p) { return true; }

extern "C" bool fn_02532a3c(void* p) { return false; }

extern "C" bool fn_02532a44(void* p) { return false; }

extern "C" bool fn_02532a4c(void*) { return true; }

extern "C" void fn_02532a54(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02532a64(const void* object) {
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

extern "C" void* fn_02532a6c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02532a8c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02532a94(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b714, data_1048b718, data_100d7a18, Token,
                            data_10485ed8, data_10486e88, data_100d7a08, Token, data_10485ed0,
                            data_10486d38, data_100d79f8);

extern "C" bool fn_02532aa0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

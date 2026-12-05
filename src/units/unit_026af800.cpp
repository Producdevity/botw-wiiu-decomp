#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_1010ee38[];

extern "C" void* fn_026af5f0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_1010ee38;
    *(unsigned*)((char*)storage + 32) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_026af65c(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_026af6b0(void*, void*) { return true; }

extern "C" void fn_026af7bc(void*) {}

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" unsigned char data_1010ee1c[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_026af7c0(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1010ee1c;
    }
    fn_030e9be0(self, (char*)self + 32, &key);
}

extern "C" unsigned data_104de114;

extern "C" float data_104de118;

extern "C" float data_104de11c;

extern "C" unsigned data_104de120;

extern "C" const float data_1010ee30;

extern "C" const float data_1010ee34;

extern "C" void fn_026af800() {
    data_104de114 = 0;
    data_104de118 = data_1010ee30;
    data_104de11c = data_1010ee34;
    data_104de120 = 0x8004efu;
}

extern "C" bool fn_026af840(void*) { return false; }

extern "C" bool fn_026af848(void*) { return false; }

extern "C" bool fn_026af850(void* p) { return true; }

extern "C" bool fn_026af858(void* p) { return false; }

extern "C" bool fn_026af860(void* p) { return false; }

extern "C" bool fn_026af868(void*) { return true; }

extern "C" void fn_026af870(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_026af880(const void* object) {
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

extern "C" void* fn_026af888(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_026af8a8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026af8b0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c5a0, data_1048c59c, data_1010ede0, Token,
                            data_10485ed8, data_10486e88, data_1010edd0, Token, data_10485ed0,
                            data_10486d38, data_1010edc0);

extern "C" bool fn_026af8bc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

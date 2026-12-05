#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_1015ce08[];

extern "C" void* fn_028ed0d0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_1015ce08;
    *(unsigned*)((char*)storage + 32) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_028ed13c(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_028ed190(void*, void*) { return true; }

extern "C" void fn_028ed338(void*) {}

extern "C" unsigned char data_1015cdf4[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" void fn_028ed33c(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1015cdf4;
    }
    fn_030e9b44(self, (char*)self + 32, &key);
}

extern "C" unsigned data_104ef4b8;

extern "C" float data_104ef4bc;

extern "C" float data_104ef4c0;

extern "C" unsigned data_104ef4c4;

extern "C" const float data_1015ce00;

extern "C" const float data_1015ce04;

extern "C" void fn_028ed37c() {
    data_104ef4b8 = 0;
    data_104ef4bc = data_1015ce00;
    data_104ef4c0 = data_1015ce04;
    data_104ef4c4 = 0x8004efu;
}

extern "C" bool fn_028ed3bc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_028ed3c8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_028ed3d4(void*) { return false; }

extern "C" bool fn_028ed3dc(void*) { return false; }

extern "C" bool fn_028ed3e4(void* p) { return true; }

extern "C" bool fn_028ed3ec(void* p) { return false; }

extern "C" bool fn_028ed3f4(void* p) { return false; }

extern "C" bool fn_028ed3fc(void*) { return true; }

extern "C" void fn_028ed404(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_028ed414(const void* object) {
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

extern "C" void* fn_028ed41c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_028ed43c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_028ed444(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048dc18, data_1048dc1c, data_1015cdcc, Token,
                            data_10485ed8, data_10486e88, data_1015cdbc, Token, data_10485ed0,
                            data_10486d38, data_1015cdac);

extern "C" bool fn_028ed450(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

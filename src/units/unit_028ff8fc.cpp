#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_1015f138[];

extern "C" void* fn_028ff690(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_1015f138;
    *(unsigned*)((char*)storage + 32) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_028ff6fc(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_028ff750(void*, void*) { return true; }

extern "C" int fn_02b5c744(int, int);

extern "C" void fn_037b8284(void* receiver, const void* key, void* value);

extern "C" int data_1015f108;

extern "C" int data_1015f110;

namespace {
struct Owner {
    int id;
    unsigned char padding_4[0x1C];
    int* otherId;
};
inline int matchesId(int a, int b) { return fn_02b5c744(a, b); }
} // namespace

extern "C" void fn_028ff758(void* object, void* output) {
    int* table = &data_1015f110;
    if (matchesId(((Owner*)object)->id, *((Owner*)object)->otherId) != 0) {
        table = &data_1015f108;
    }
    fn_037b8284(object, table, output);
}

extern "C" void fn_028ff8b8(void*) {}

extern "C" unsigned char data_1015f128[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" void fn_028ff8bc(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1015f128;
    }
    fn_030e9b44(self, (char*)self + 32, &key);
}

extern "C" unsigned data_104effd4;

extern "C" float data_104effd8;

extern "C" float data_104effdc;

extern "C" unsigned data_104effe0;

extern "C" const float data_1015f130;

extern "C" const float data_1015f134;

extern "C" void fn_028ff8fc() {
    data_104effd4 = 0;
    data_104effd8 = data_1015f130;
    data_104effdc = data_1015f134;
    data_104effe0 = 0x8004efu;
}

extern "C" bool fn_028ff93c(void*) { return false; }

extern "C" bool fn_028ff944(void*) { return false; }

extern "C" bool fn_028ff94c(void* p) { return true; }

extern "C" bool fn_028ff954(void* p) { return false; }

extern "C" bool fn_028ff95c(void* p) { return false; }

extern "C" bool fn_028ff964(void*) { return true; }

extern "C" void fn_028ff96c(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_028ff97c(const void* object) {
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

extern "C" void* fn_028ff984(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_028ff9a4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_028ff9ac(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048dc94, data_1048dc98, data_1015f0f8, Token,
                            data_10485ed8, data_10486e88, data_1015f0e8, Token, data_10485ed0,
                            data_10486d38, data_1015f0d8);

extern "C" bool fn_028ff9b8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

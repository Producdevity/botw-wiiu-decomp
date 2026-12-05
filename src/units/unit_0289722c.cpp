#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02896bfc(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02896c50(void*, void*) { return true; }

typedef int s32;

typedef float f32;

extern "C" void fn_037b8284(void*, const void*, void*);

extern "C" f32 data_10150df4;

extern "C" s32 data_10150df8;

namespace {
struct Object {
    char padding_0[0x24];
    f32 value;
};
} // namespace

extern "C" void fn_02896c58(void* object, void* argument) {
    fn_037b8284(object, &data_10150df8, argument);
    ((Object*)object)->value = data_10150df4;
}

extern "C" void fn_02896d98(void*) {}

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" unsigned char data_10150e04[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_02896d9c(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10150e04;
    }
    fn_030e9b44(self, (char*)self + 32, &key);
}

extern "C" bool fn_02896ddc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02896de8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02896df4(void*) { return false; }

extern "C" bool fn_02896dfc(void*) { return false; }

extern "C" bool fn_02896e04(void* p) { return true; }

extern "C" bool fn_02896e0c(void* p) { return false; }

extern "C" bool fn_02896e14(void* p) { return false; }

extern "C" bool fn_02896e1c(void*) { return true; }

extern "C" void fn_02896e24(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02896e34(const void* object) {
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

extern "C" void* fn_02896e3c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02896e5c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02896e64(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048d68c, data_1048d688, data_10150de4, Token,
                            data_10485ed8, data_10486e88, data_10150dd4, Token, data_10485ed0,
                            data_10486d38, data_10150dc4);

extern "C" bool fn_02896e70(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02897408(void*, const void*);

extern "C" unsigned char data_10150f9c[];

extern "C" void* fn_02896f2c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(80);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02897408(storage, a);
    *(const void**)((char*)storage + 12) = data_10150f9c;
    *(unsigned*)((char*)storage + 72) = 0;
    *(unsigned*)((char*)storage + 76) = 0;
    return storage;
}

extern "C" void fn_02896f9c(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" unsigned char data_10150f74[];

extern "C" unsigned char data_10150f60[];

extern "C" void fn_0289783c(void*);

extern "C" void fn_02897000(void* self) {
    SafeString key;
    if (true) {
        fn_0289783c(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10150f74;
        fn_030e9b44(self, (char*)self + 72, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10150f60;
    }
    fn_030e9b44(self, (char*)self + 76, &key);
}

extern "C" unsigned data_104ec344;

extern "C" float data_104ec348;

extern "C" float data_104ec34c;

extern "C" unsigned data_104ec350;

extern "C" const float data_10150f94;

extern "C" const float data_10150f98;

extern "C" void fn_0289722c() {
    data_104ec344 = 0;
    data_104ec348 = data_10150f94;
    data_104ec34c = data_10150f98;
    data_104ec350 = 0x8004efu;
}

extern "C" bool fn_0289726c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02897278(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02897284(void*) { return false; }

extern "C" bool fn_0289728c(void*) { return false; }

extern "C" bool fn_02897294(void* p) { return true; }

extern "C" bool fn_0289729c(void* p) { return false; }

extern "C" bool fn_028972a4(void* p) { return false; }

extern "C" bool fn_028972ac(void*) { return true; }

extern "C" void fn_028972b4(void*) {}

extern "C" int fn_028972c4(const void* object) {
    return static_cast<const PointerArrayCount*>(object)->count;
}

extern "C" void* fn_028972cc(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_028972ec(void*, const void*) { return false; }

extern "C" void fn_028972f4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" unsigned fn_02897300(void* p) { return *(unsigned*)(*(char**)((char*)p + 40) + 0); }

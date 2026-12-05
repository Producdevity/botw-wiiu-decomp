#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_1014fdf4[];

extern "C" void* fn_028921b4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_1014fdf4;
    *(unsigned*)((char*)storage + 32) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02892220(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02892274(void*, void*) { return true; }

extern "C" void fn_0289238c(void*) {}

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" unsigned char data_1014fdcc[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_02892390(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1014fdcc;
    }
    fn_030e9d18(self, (char*)self + 32, &key);
}

extern "C" unsigned data_104ec280;

extern "C" float data_104ec284;

extern "C" float data_104ec288;

extern "C" unsigned data_104ec28c;

extern "C" const float data_1014fdec;

extern "C" const float data_1014fdf0;

extern "C" void fn_0289245c() {
    data_104ec280 = 0;
    data_104ec284 = data_1014fdec;
    data_104ec288 = data_1014fdf0;
    data_104ec28c = 0x8004efu;
}

extern "C" bool fn_0289249c(void*) { return false; }

extern "C" bool fn_028924a4(void*) { return false; }

extern "C" bool fn_028924ac(void* p) { return true; }

extern "C" bool fn_028924b4(void* p) { return false; }

extern "C" bool fn_028924bc(void* p) { return false; }

extern "C" bool fn_028924c4(void*) { return true; }

extern "C" void fn_028924cc(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_028924dc(const void* object) {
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

extern "C" void* fn_028924e4(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02892504(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0289250c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048d948, data_1048d94c, data_1014fd94, Token,
                            data_10485ed8, data_10486e88, data_1014fd84, Token, data_10485ed0,
                            data_10486d38, data_1014fd74);

extern "C" bool fn_02892518(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

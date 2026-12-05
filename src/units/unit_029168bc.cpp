#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_10163e14[];

extern "C" void* fn_0291635c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_10163e14;
    *(unsigned*)((char*)storage + 32) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_029163c8(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_0291641c(void*, void*) { return true; }

extern "C" void fn_02916878(void*) {}

extern "C" unsigned char data_10163df8[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_030e9ff4(void*, void*, const SafeString*);

extern "C" void fn_0291687c(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10163df8;
    }
    fn_030e9ff4(self, (char*)self + 32, &key);
}

extern "C" unsigned data_104f0f48;

extern "C" float data_104f0f4c;

extern "C" float data_104f0f50;

extern "C" unsigned data_104f0f54;

extern "C" const float data_10163e0c;

extern "C" const float data_10163e10;

extern "C" void fn_029168bc() {
    data_104f0f48 = 0;
    data_104f0f4c = data_10163e0c;
    data_104f0f50 = data_10163e10;
    data_104f0f54 = 0x8004efu;
}

extern "C" bool fn_029168fc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02916908(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02916914(void*) { return false; }

extern "C" bool fn_0291691c(void*) { return false; }

extern "C" bool fn_02916924(void* p) { return true; }

extern "C" bool fn_0291692c(void* p) { return false; }

extern "C" bool fn_02916934(void* p) { return false; }

extern "C" bool fn_0291693c(void*) { return true; }

extern "C" void fn_02916944(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02916954(const void* object) {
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

extern "C" void* fn_0291695c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0291697c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02916984(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048ddcc, data_1048ddd0, data_10163d88, Token,
                            data_10485ed8, data_10486e88, data_10163d78, Token, data_10485ed0,
                            data_10486d38, data_10163d68);

extern "C" bool fn_02916990(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

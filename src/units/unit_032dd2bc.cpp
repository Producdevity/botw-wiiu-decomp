#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_102aaba8[];

extern "C" void* fn_032dca00(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(40);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_102aaba8;
    *(unsigned*)((char*)storage + 32) = 0;
    *(unsigned*)((char*)storage + 36) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_032dca70(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_032dcac4(void*, void*) { return true; }

extern "C" void fn_032dd150(void*) {}

extern "C" unsigned data_1054d4ac;

extern "C" float data_1054d4b0;

extern "C" float data_1054d4b4;

extern "C" unsigned data_1054d4b8;

extern "C" const float data_102aaba0;

extern "C" const float data_102aaba4;

extern "C" void fn_032dd2bc() {
    data_1054d4ac = 0;
    data_1054d4b0 = data_102aaba0;
    data_1054d4b4 = data_102aaba4;
    data_1054d4b8 = 0x8004efu;
}

extern "C" bool fn_032dd2fc(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_032dd44c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_032dd458(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_032dd464(void*) { return false; }

extern "C" bool fn_032dd46c(void*) { return false; }

extern "C" bool fn_032dd474(void* p) { return true; }

extern "C" bool fn_032dd47c(void* p) { return false; }

extern "C" bool fn_032dd484(void* p) { return false; }

extern "C" bool fn_032dd48c(void*) { return true; }

extern "C" void fn_032dd494(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_032dd634(const void* object) {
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

extern "C" void* fn_032dd63c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_032dd65c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_032dd664(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10490240, data_10492d90, data_102aab24, Token,
                            data_10485ed8, data_10486e88, data_102aab14, Token, data_10485ed0,
                            data_10486d38, data_102aab04);

extern "C" bool fn_032dd670(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

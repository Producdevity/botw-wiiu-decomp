#include "botw/runtime_type_chain.h"
#include "botw/teardown.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_103280f8[];

extern "C" void* fn_0385bd84(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_103280f8;
    return storage;
}

extern "C" bool fn_0385bde8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0385bdf4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0385be00(void* p) { return false; }

extern "C" bool fn_0385be08(void* p) { return false; }

extern "C" bool fn_0385be10(void* p) { return true; }

extern "C" bool fn_0385be18(void* p) { return true; }

extern "C" bool fn_0385be28(void* p) { return false; }

extern "C" bool fn_0385be30(void* p) { return false; }

extern "C" bool fn_0385be38(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0385be50(const void* object) {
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

extern "C" void* fn_0385be58(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0385be78(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0385be80(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10495f18, data_1049664c, data_103280e8, Token,
                            data_10485ed8, data_10486e88, data_103280d8, Token, data_10485ed0,
                            data_10486d38, data_103280c8);

extern "C" bool fn_0385be8c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0385bf48(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" bool fn_0385bf9c(const unsigned char*) { return true; }

extern "C" unsigned data_10580d7c;

extern "C" float data_10580d80;

extern "C" float data_10580d84;

extern "C" unsigned data_10580d88;

extern "C" const float data_10328214;

extern "C" const float data_10328218;

extern "C" void fn_0385c66c() {
    data_10580d7c = 0;
    data_10580d80 = data_10328214;
    data_10580d84 = data_10328218;
    data_10580d88 = 0x8004efu;
}

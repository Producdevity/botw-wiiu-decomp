#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_10123f50[];

extern "C" void* fn_02750920(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_10123f50;
    *(unsigned*)((char*)storage + 32) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0275098c(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_027509e0(void*, void*) { return true; }

extern "C" void fn_030ea164(void*, void*, void*);

extern "C" unsigned char data_10123f2c[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_027511d0(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10123f2c;
    }
    fn_030ea164(self, (char*)self + 32, &key);
}

extern "C" bool fn_02751438(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_027515ac(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_027515b8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_027515c4(void*) { return false; }

extern "C" bool fn_027515cc(void*) { return false; }

extern "C" bool fn_027515d4(void* p) { return true; }

extern "C" bool fn_027515dc(void* p) { return false; }

extern "C" bool fn_027515e4(void* p) { return false; }

extern "C" bool fn_027515ec(void*) { return true; }

extern "C" void fn_027515f4(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02751750(const void* object) {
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

extern "C" void* fn_02751758(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02751778(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02751780(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048cb50, data_1048cb4c, data_10123e78, Token,
                            data_10485ed8, data_10486e88, data_10123e68, Token, data_10485ed0,
                            data_10486d38, data_10123e58);

extern "C" bool fn_0275178c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

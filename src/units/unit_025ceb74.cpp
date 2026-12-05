#include "botw/safe_string.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_100ee760[];

extern "C" void* fn_025ce574(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_100ee760;
    *(unsigned*)((char*)storage + 32) = 0;
    return storage;
}

extern "C" bool fn_025ce5e0(void*, void*) { return true; }

extern "C" unsigned char data_100ee750[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" void fn_025ceb34(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_100ee750;
    }
    fn_030e9b44(self, (char*)self + 32, &key);
}

extern "C" bool fn_025cebc8(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_025ced3c(void*) { return false; }

extern "C" bool fn_025ced44(void*) { return false; }

extern "C" bool fn_025ced4c(void* p) { return true; }

extern "C" bool fn_025ced54(void* p) { return false; }

extern "C" bool fn_025ced5c(void* p) { return false; }

extern "C" bool fn_025ced64(void*) { return true; }

extern "C" void fn_025ced6c(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_025ceec8(const void* object) {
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

extern "C" void* fn_025ceed0(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_025ceef0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_025ceef8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048bd9c, data_1048bda0, data_100ee6e4, Token,
                            data_10485ed8, data_10486e88, data_100ee6d4, Token, data_10485ed0,
                            data_10486d38, data_100ee6c4);

extern "C" bool fn_025cef04(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

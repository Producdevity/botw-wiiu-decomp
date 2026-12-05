#include "botw/virtual_child_forwarding.h"
#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02858330(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_36();
}

extern "C" float fn_0285836c(void* p) { return *(float*)((char*)p + 64); }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_10147450[];

extern "C" void* fn_02858374(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_10147450;
    *(unsigned*)((char*)storage + 32) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_028583e0(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02858434(void* p) { return true; }

extern "C" void fn_030ea284(void*, void*, void*);

extern "C" unsigned char data_10147434[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_02858520(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10147434;
    }
    fn_030ea284(self, (char*)self + 32, &key);
}

extern "C" unsigned data_104e98e4;

extern "C" float data_104e98e8;

extern "C" float data_104e98ec;

extern "C" unsigned data_104e98f0;

extern "C" const float data_10147448;

extern "C" const float data_1014744c;

extern "C" void fn_02858564() {
    data_104e98e4 = 0;
    data_104e98e8 = data_10147448;
    data_104e98ec = data_1014744c;
    data_104e98f0 = 0x8004efu;
}

extern "C" bool fn_028585a4(void* p) { return false; }

extern "C" bool fn_028585ac(void* p) { return false; }

extern "C" bool fn_028585b4(void* p) { return true; }

extern "C" bool fn_028585bc(void* p) { return false; }

extern "C" bool fn_028585c4(void* p) { return false; }

extern "C" bool fn_028585cc(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_028585e4(const void* object) {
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

extern "C" void* fn_028585ec(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0285860c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02858614(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048d6f0, data_1048d6f4, data_10147414, Token,
                            data_10485ed8, data_10486e88, data_10147404, Token, data_10485ed0,
                            data_10486d38, data_101473f4);

extern "C" bool fn_02858620(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

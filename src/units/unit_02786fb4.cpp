#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_1012c31c[];

extern "C" void* fn_02786db0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_1012c31c;
    *(unsigned*)((char*)storage + 32) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02786e1c(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02786e70(void*, void*) { return true; }

extern "C" void fn_02786ea8(void*) {}

extern "C" unsigned char data_1012c2fc[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_030e9ff4(void*, void*, const SafeString*);

extern "C" void fn_02786eac(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1012c2fc;
    }
    fn_030e9ff4(self, (char*)self + 32, &key);
}

extern "C" unsigned data_104e41c4;

extern "C" float data_104e41c8;

extern "C" float data_104e41cc;

extern "C" unsigned data_104e41d0;

extern "C" const float data_1012c314;

extern "C" const float data_1012c318;

extern "C" void fn_02786fb4() {
    data_104e41c4 = 0;
    data_104e41c8 = data_1012c314;
    data_104e41cc = data_1012c318;
    data_104e41d0 = 0x8004efu;
}

extern "C" bool fn_02786ff4(void*) { return false; }

extern "C" bool fn_02786ffc(void*) { return false; }

extern "C" bool fn_02787004(void* p) { return true; }

extern "C" bool fn_0278700c(void* p) { return false; }

extern "C" bool fn_02787014(void* p) { return false; }

extern "C" bool fn_0278701c(void*) { return true; }

extern "C" void fn_02787024(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02787034(const void* object) {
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

extern "C" void* fn_0278703c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0278705c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02787064(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048cdb8, data_1048cdbc, data_1012c2dc, Token,
                            data_10485ed8, data_10486e88, data_1012c2cc, Token, data_10485ed0,
                            data_10486d38, data_1012c2bc);

extern "C" bool fn_02787070(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

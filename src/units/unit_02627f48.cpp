#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_child_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_029022ac(void* object, unsigned flags);

extern "C" void fn_02627a54(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_029022ac, 0, 0>(object, release_flags);
}

extern "C" unsigned char data_100fa1a4[];

extern "C" unsigned char data_100fa194[];

extern "C" unsigned char data_100fa1b4[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_02902538(void*);

extern "C" bool fn_030e9b44(const void*, void*, const void*);

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" void fn_02627d80(void* self) {
    SafeString key;
    if (true) {
        if (true) {
            fn_02902538(self);
            key.vtable = &data_10263910;
            key.string = (const char*)data_100fa1a4;
            fn_030e9b44(self, (char*)self + 92, &key);
            key.vtable = &data_10263910;
            key.string = (const char*)data_100fa194;
        }
        fn_030e9be0(self, (char*)self + 96, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100fa1a4;
        key.string = (const char*)data_100fa1b4;
    }
    fn_030e9aa8(self, (char*)self + 100, &key);
}

extern "C" bool fn_026280a8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_026280b4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_026280c0(void* p) { return false; }

extern "C" bool fn_026280c8(void* p) { return false; }

extern "C" bool fn_026280d0(void* p) { return true; }

extern "C" bool fn_026280d8(void* p) { return false; }

extern "C" bool fn_026280e0(void* p) { return false; }

extern "C" bool fn_026280e8(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02628100(const void* object) {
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
    unsigned char unknown_0[24];
    PointerArray array;
};
} // namespace

extern "C" void* fn_02628108(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02628128(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02628130(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_0262813c(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

typedef bool (*Query)(void*);

extern "C" bool fn_02628178(void* p) {
    void* const* vtable = *(void* const* const*)((char*)p + 12);
    return !((Query)vtable[83])(p);
}

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048c04c, data_1048c050, data_100fa158, Pointer,
                            data_1048bbd8, data_1048bbdc, data_100fa148, Pointer, data_1048b288,
                            data_1048b284, data_100fa138, Token, data_10485ed8, data_10486e88,
                            data_100fa128, Token, data_10485ed0, data_10486d38, data_100fa118);

extern "C" bool fn_026281ac(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

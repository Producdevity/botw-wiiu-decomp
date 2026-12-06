extern "C" bool fn_0249458c(void* p) { return true; }

extern "C" bool fn_02494594(void* p) { return true; }

typedef int s32;

namespace {
struct VtableInitTarget {
    char unknown_0[0xA4];
    s32* vtable;
};
} // namespace

extern "C" void fn_024948a8(void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" s32 data_100c35cc;

extern "C" void* fn_0249459c(void* self) {
    VtableInitTarget* object = static_cast<VtableInitTarget*>(self);
    if (object != 0 || (object = static_cast<VtableInitTarget*>(fn_0308e578(0xA8U)), object != 0)) {
        fn_024948a8(object);
        object->vtable = &data_100c35cc;
    }
    return object;
}

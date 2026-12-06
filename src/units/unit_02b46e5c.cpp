extern "C" bool fn_02b46d08(void* p) { return true; }

typedef int s32;

extern "C" void* fn_0308e578(unsigned);

extern "C" s32 data_101ae840;

namespace {
struct VtableValueRecord {
    s32* vtable;
    s32 value;
};
} // namespace

extern "C" void fn_02b46d10(void* storage) {
    VtableValueRecord* object = static_cast<VtableValueRecord*>(storage);
    if ((object != 0) || ((object = static_cast<VtableValueRecord*>(fn_0308e578(8U))) != 0)) {
        object->value = 0;
        object->vtable = &data_101ae840;
    }
}

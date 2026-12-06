extern "C" bool fn_0378da88(void*);

extern "C" bool fn_0378dacc(void*, void*);

namespace {
struct SlotHandleOwner {
    char unknown_0[0xC];
    char slot;
};
} // namespace

extern "C" int fn_02b3e9a0(void* object, void* handle) {
    if (fn_0378da88(handle) && fn_0378dacc(&static_cast<SlotHandleOwner*>(object)->slot, handle)) {
        return 1;
    }
    return 0;
}

struct HandleSlot {
    bool locked;
    unsigned char unknown_1[15];
    unsigned int handle;
    unsigned char unknown_14[4];
    short first;
    short second;
};
typedef char HandleSlotSize[sizeof(HandleSlot) == 28 ? 1 : -1];

extern "C" void fn_030b0cb8(unsigned int* destination, const unsigned int* source);

extern "C" void fn_02b1d3f4(HandleSlot* slot, const unsigned int* handle) {
    if (slot->locked)
        return;
    fn_030b0cb8(&slot->handle, handle);
    slot->second = -1;
    slot->first = -1;
}

extern "C" void fn_02b1d8c4(void*, void*, int) {}

extern "C" void fn_02b1e4f4(int a0, int a1, int a2) {}

extern "C" void fn_02b22eac(int a0, int a1, int a2, int a3, int a4, float f0) {}

extern "C" void fn_02b24404(float* values, float value) { values[488] = value; }

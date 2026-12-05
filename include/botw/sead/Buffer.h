#ifndef BOTW_SEAD_BUFFER_H
#define BOTW_SEAD_BUFFER_H

namespace sead {

// Bounds-checked array view: an out-of-range index yields element 0.
template <class T> class Buffer {
  public:
    bool isRangeValid(unsigned index) const { return index < static_cast<unsigned>(mSize); }

    T& operator[](unsigned index) const {
        T* entry = mBuffer;
        if (isRangeValid(index))
            entry = mBuffer + index;
        return *entry;
    }

    int size() const { return mSize; }

    int mSize;
    T* mBuffer;
};

} // namespace sead

#endif

namespace sjtu {
    class CrossArray{
    private:
        int **lines_;           // pointers to int arrays for each line
        int *sizes_;            // size of each line (0 if nullptr)
        int capacity_;          // maximum number of lines allowed
        int count_;             // number of inserted arrays (lines with indices [0, count_-1])

        // helper to compute total elements
        int total_elements_() const {
            int total = 0;
            for (int i = 0; i < capacity_; ++i) {
                if (lines_[i] != nullptr) total += sizes_[i];
            }
            return total;
        }
    public:
        explicit CrossArray(int lines) : lines_(nullptr), sizes_(nullptr), capacity_(lines), count_(0) {
            if (capacity_ < 0) capacity_ = 0;
            lines_ = capacity_ ? new int*[capacity_] : nullptr;
            sizes_ = capacity_ ? new int[capacity_] : nullptr;
            for (int i = 0; i < capacity_; ++i) {
                lines_[i] = nullptr;
                sizes_[i] = 0;
            }
        }

        CrossArray(const CrossArray & o) : lines_(nullptr), sizes_(nullptr), capacity_(o.capacity_), count_(o.count_) {
            lines_ = capacity_ ? new int*[capacity_] : nullptr;
            sizes_ = capacity_ ? new int[capacity_] : nullptr;
            for (int i = 0; i < capacity_; ++i) {
                if (o.lines_[i] != nullptr && o.sizes_[i] > 0) {
                    sizes_[i] = o.sizes_[i];
                    lines_[i] = new int[sizes_[i]];
                    for (int j = 0; j < sizes_[i]; ++j) lines_[i][j] = o.lines_[i][j];
                } else {
                    lines_[i] = nullptr;
                    sizes_[i] = 0;
                }
            }
        }

        CrossArray & WhichGreater(CrossArray & o) {
            int a = total_elements_();
            int b = o.total_elements_();
            return (a >= b) ? *this : o;
        }

        bool IsSame(const CrossArray & o) {
            return lines_ == o.lines_;
        }

        bool InsertArrays(const int * Input, int size) {
            if (count_ >= capacity_) return false;
            if (size < 0) return false;
            if (size == 0) {
                lines_[count_] = nullptr;
                sizes_[count_] = 0;
                ++count_;
                return true;
            }
            int *arr = new int[size];
            for (int i = 0; i < size; ++i) arr[i] = Input[i];
            lines_[count_] = arr;
            sizes_[count_] = size;
            ++count_;
            return true;
        }

        void AppendArrays(const int * Input,int Line,int size) {
            int oldSize = sizes_[Line];
            int newSize = oldSize + size;
            int *oldArr = lines_[Line];
            int *newArr = new int[newSize];
            for (int i = 0; i < oldSize; ++i) newArr[i] = oldArr[i];
            for (int i = 0; i < size; ++i) newArr[oldSize + i] = Input[i];
            delete [] oldArr;
            lines_[Line] = newArr;
            sizes_[Line] = newSize;
        }

        void DoubleCrossLength() {
            int newCap = capacity_ * 2;
            int **newLines = newCap ? new int*[newCap] : nullptr;
            int *newSizes = newCap ? new int[newCap] : nullptr;
            for (int i = 0; i < newCap; ++i) {
                newLines[i] = nullptr;
                newSizes[i] = 0;
            }
            for (int i = 0; i < capacity_; ++i) {
                newLines[i] = lines_[i];
                newSizes[i] = sizes_[i];
            }
            delete [] lines_;
            delete [] sizes_;
            lines_ = newLines;
            sizes_ = newSizes;
            capacity_ = newCap;
        }

        const int * AtArray(int i) {
            return lines_[i];
        }

        int & At(int i , int j) {
            return lines_[i][j];
        }

        ~CrossArray() {
            if (lines_) {
                for (int i = 0; i < capacity_; ++i) {
                    delete [] lines_[i];
                    lines_[i] = nullptr;
                }
                delete [] lines_;
                lines_ = nullptr;
            }
            if (sizes_) {
                delete [] sizes_;
                sizes_ = nullptr;
            }
            capacity_ = 0;
            count_ = 0;
        }

    };
}

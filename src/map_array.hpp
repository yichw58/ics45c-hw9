#ifndef MAP_ARRAY_HPP
#define MAP_ARRAY_HPP

#include <algorithm>
#include <iterator>
#include <ranges>
#include <utility>
#include <vector>

template <typename Key, typename Value>
class MapArray {
public:
    class ArrayIterator {
    public:
        // Iterator traits:
        using iterator_category = std::random_access_iterator_tag;
        using value_type = std::pair<Key, Value>;
        using difference_type = std::ptrdiff_t;
        using pointer = value_type*;
        using reference = value_type&;

        explicit ArrayIterator(std::pair<Key, Value>* ptr = nullptr){
            this->ptr = ptr;
        }

        ArrayIterator& operator++(){
            ptr++;
            return *this;
        }

        ArrayIterator& operator--(){   
            ptr--;
            return *this;
        }

        ArrayIterator operator++(int){
            ArrayIterator curr = *this;
            ptr++;
            return curr;
        }

        ArrayIterator operator--(int){
            ArrayIterator curr = *this;
            ptr--;
            return curr;
        }

        ArrayIterator& operator+=(difference_type d){
            ptr += d;
            return *this;
        }

        ArrayIterator& operator-=(difference_type d){
            ptr -= d;
            return *this;
        }

        friend ArrayIterator operator+(ArrayIterator it, difference_type d){
            it += d;
            return it;
        }

        friend ArrayIterator operator+(difference_type d, ArrayIterator it){
            it += d;
            return it;
        }

        friend ArrayIterator operator-(ArrayIterator it, difference_type d){
            it -= d;
            return it;
        }

        friend difference_type operator-(ArrayIterator lhs, ArrayIterator rhs){
            return lhs.ptr - rhs.ptr;
        }

        auto operator<=>(const ArrayIterator& other) const = default;

        std::pair<Key, Value>& operator*() const{
            return *ptr;
        }

        std::pair<Key, Value>* operator->() const{
            return ptr;
        }
        std::pair<Key, Value>& operator[](difference_type d) const{
            return *(ptr + d);
        }

    private:
        std::pair<Key, Value>* ptr;
    };

    // Container traits:
    using value_type = std::pair<Key, Value>;
    using iterator = ArrayIterator;
    // Normally there would also be a const_iterator

ArrayIterator begin() {
    return ArrayIterator(data.data());
}

ArrayIterator end() {
    return ArrayIterator(data.data() + data.size());
}

// returns a reference to the value for key, inserting a
// value-initialized value in sorted position if the key is not here yet
Value& operator[](const Key& key) {
    auto it = std::lower_bound(
        data.begin(), data.end(), key,
        [](const auto& p, const Key& k) {
            return p.first < k;
        }
    );

    if (it == data.end() || key < it->first) {
        it = data.insert(it, std::pair<Key, Value>{key, Value{}});
    }

    return it->second;
}

private:
    std::vector<std::pair<Key, Value>> data;
};

#endif

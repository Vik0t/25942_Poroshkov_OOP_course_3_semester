# CircularBuffer

The default buffer has zero capacity. A capacity alone creates an empty buffer. Supplying a character fills every slot. Copy construction and assignment copy the sequence into independent storage. Destruction releases storage. `swap` exchanges the entire state.

`size` counts stored characters. `capacity` counts all slots. `reserve` counts unused slots. `empty` and `full` test for zero used and zero free slots respectively.

`operator[]` requires a valid zero-based index. `at` checks it. `front` and `back` return references to the first and last elements. Const access returns read-only references. Invalid checked indices, ranges and operations requiring a missing element throw `out_of_range`.

`push_front` and `push_back` overwrite the opposite end when full and do nothing at zero capacity. `pop_front` and `pop_back` remove one element. `insert(pos, item)` shifts the suffix right, discarding the last item if full. Inserting at size uses `push_back`. `erase(first, last)` removes the half-open range. `clear` removes all items without freeing storage.

`rotate(i)` makes element i the first. `is_linearized` tests whether the first slot is at offset zero. `linearize` restores this layout and returns the storage pointer, null at zero capacity. Reallocation invalidates references and pointers.

`set_capacity(n)` keeps the first n elements when shrinking. `resize(n, item)` discards the tail or appends copies of item, increasing capacity if needed. Negative sizes and capacities throw `invalid_argument`. The default item is a zero byte.

Equality and inequality compare the logical sequences regardless of capacity and offset.

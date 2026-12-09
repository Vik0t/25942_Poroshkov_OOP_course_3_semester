# BitArray

The default constructor creates an empty array. `BitArray(n, value)` copies the low bits of an unsigned long, starting at index 0. Higher positions are zero. Copies and assignments own independent storage. Destruction releases it. `swap` exchanges both arrays.

`size` counts positions. `empty` checks for zero size. `resize(n, value)` keeps the low positions and fills new ones with value (default false). Negative lengths throw `invalid_argument`. `push_back` appends a high bit and throws `length_error` at the size limit. `clear` removes all positions.

`operator[]` reads one bit. `set(i, value)` writes it and defaults to true. `reset(i)` clears it. Invalid indices throw `out_of_range`. With no index, `set` and `reset` affect every bit. Both return the array by reference.

`count` counts set bits. `any` and `none` test whether this count is positive or zero. `to_string` prints high bits first, including leading zeros. Equality and inequality compare both size and contents.

`&`, `|` and `^` combine matching positions. Different lengths throw `invalid_argument` because some positions would have no match. `~` inverts each bit. Left and right shifts keep the size and fill vacant positions with zeros. Negative shifts throw `invalid_argument`. Compound operators modify the left operand and return a reference to it.

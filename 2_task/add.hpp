template <typename T_out, typename T1>
T_out extended_add(const T1& x, const T1& y) {
	return static_cast<T_out>(x + y);
}


template <typename T1>
T1 add(const T1& x, const T1& y) {
	return (x + y);
}
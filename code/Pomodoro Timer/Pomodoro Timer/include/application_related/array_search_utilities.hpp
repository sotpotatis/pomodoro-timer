#pragma once
// Returns length-1 if value is greater than every element in array[0...length-1].
template <typename T>
int find_first_index_greater_than_or_equal_to(T value, const T* array, int length){
	for (int i = 0; i < length; i++){
		if (array[i] >= value){
			return i;
		}
	}
	return length-1;
};
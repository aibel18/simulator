
#include <queue>

template <typename Type>
class MemoryManager{
public:
	static queue<Type*> trash;
	static Type* memory;
	static void reserve(int size){
		if (memory) return;
		memory = new Type[size];
		for (int i = 0; i < size; i++) trash.push(&memory[i]);
	}
	static Type* alloc(){
		ASSERT_(trash.size(), "NO TRASH");
		Type* n = trash.front();
		trash.pop();
		return n;
	}
	static void free(Type* n){
		trash.push(n);
	}
};
template <typename Type>
Type* MemoryManager<Type>::memory = NULL;
template <typename Type>
queue<Type*> MemoryManager<Type>::trash;

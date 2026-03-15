

template <typename Type>
class List{
public:

	static MemoryManager<Type> memory;

	Type *first;
	Type *last;
	int size;

	List(){
		first = NULL;
		last = NULL;
		size = 0;
	}

	Type* create(){
		Type *n = memory.alloc();
		n->next = NULL;
		if (!first) first = n;
		else last->next = n;
		n->prev = last;
		last = n;
		size++;
		return n;
	}

	void remove(Type* n){
		if (n == first) first = (Type*) n->next;
		if (n == last) last = (Type*) n->prev;
		if (n->prev) n->prev->next = (Type*) n->next;
		if (n->next) n->next->prev = (Type*)n->prev;
		memory.free(n);
		size--;
	}

	void clear(){
		auto t = first;
		while (t){
			memory.free(t);
			t = t->next;
		}
		first = last = NULL;
		size = 0;
	}

	static void reserve(int size){
		memory.reserve(size);
	}

	class iterator
	{
	public:
		Type* node;

		iterator(Type* n) : node(n) {}
		iterator() : node(NULL) {}

		iterator& operator ++() {
			node = (Type*)node->next;
			return *this;
		}
		iterator& operator --() {
			node = (Type*)node->prev;
			return *this;
		}

		bool operator ==(const iterator &other) const { return node == other.node; }
		bool operator !=(const iterator &other) const { return node != other.node; }

		Type* & operator * () {
			return this->node;
		}

	};
	iterator begin() const  { return iterator(first); }
	iterator end() const  { return iterator(NULL); }


	Type* search(Type *value){

		for (auto n : *this){
			if (n == value) return n;
		}
		return NULL;
	}

};
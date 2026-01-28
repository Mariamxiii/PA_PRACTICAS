#ifndef BSNODE_H
#define BSNODE_H

#include <ostream>

template <typename T> 
class BSNode {
    public:
        T elem;
	BSNode<T>* left;
	BSNode<T>* right;
	BSNode(T e, BSNode<T>* l=nullptr, BSNode<T>* r=nullptr) : elem(e), left(l), right(r){}
	friend std::ostream& operator<<(std::ostream &out, const BSNode<T> &bsn){
		out << bsn.elem;
		return out;
	}
    
};

#endif

#include "BinaryTree.h"

#include <stdlib.h>
#include <memory.h>

/*
*	명칭 : BinaryTree_Create 
*	기능 : 트리를 만든다.
*	출력 : 없음
*	입력 : 없음
*/
void BinaryTree_Create(BinaryTree* binaryTree) {
	binaryTree->root = NULL;
	binaryTree->length = 0;
	binaryTree->balance = 0;
}

/*
*	명칭 : BinaryTree_Insert
*	기능 : 키를 삽입한다.
*	출력 : 위치
*	입력 : 키
*/
BinaryNode* BinaryTree_Insert(BinaryTree* binaryTree, void* key, size_t size, int (*compare)(void*, void*)) {
	BinaryNode* index;
	BinaryNode* parent=NULL;
	BinaryNode* it;

	it = binaryTree->root;
	while (it != NULL)
	{
		parent = it;
		if (compare((it+1), key)>0)
		{
			it = it->left;
		}
		else
		{
			it = it->right;
		}
	}

	index = (BinaryNode*)malloc(sizeof(BinaryNode) + size);
	index->left = NULL;
	memcpy(index + 1, key, size);
	index->right = NULL;

	if (parent != NULL)
	{
		if (compare(parent+1, key) > 0)
		{
			parent->left = index;
		}
		else
		{
			parent->right = index;
		}

		if (compare(binaryTree->root+1, key) > 0)
		{
			binaryTree->balance--;
		}
		else
		{
			binaryTree->balance++;
		}
	}
	else
	{
		binaryTree->root = index;
	}

	binaryTree->length++;

	return index;
}

/*
*	명칭 : Search
*	기능 : 키를 찾는다.
*	출력 : 위치
*	입력 : 키
*/
BinaryNode* Search(BinaryTree* binaryTree, void* key, int (*compare)(void*, void*)) {
	BinaryNode* it;

	it = binaryTree->root;
	while (it != NULL && compare(it+1, key) != 0)
	{
		if (compare(it+1, key) > 0)
		{
			it = it->left;
		}
		else
		{
			it = it->right;
		}
	}

	return it;
}

/*
*	명칭 : BinaryTree_Delete
*	기능 : 키를 지운다.
*	출력 : 위치
*	입력 : 키
*/
BinaryNode* BinaryTree_Delete(BinaryTree* binaryTree, void* key, size_t size, int (*compare)(void*, void*)) {
	BinaryNode* index;
	BinaryNode* parent = NULL;
	BinaryNode* alternativeParent = NULL;
	BinaryNode* alternative = NULL;
	BinaryNode* it;
	void* rootKey;

	it = binaryTree->root;
	while (compare(it+1, key) != 0)
	{
		parent = it;
		if (compare(it+1, key) > 0)
		{
			it = it->left;
		}
		else
		{
			it = it->right;
		}
	}
	index = it;

	it = index->right;
	while (it != NULL)
	{
		alternativeParent = alternative;
		alternative = it;
		it = it->left;
	}

	if (alternative == NULL)
	{
		it = index->left;
	}

	while (it != NULL)
	{
		alternativeParent = alternative;
		alternative = it;
		it = it->right;
	}

	if (alternativeParent != NULL)
	{
		if (compare(alternativeParent+1, alternative+1) > 0)
		{
			alternativeParent->left = alternative->right;
		}
		else
		{
			alternativeParent->right = alternative->left;
		}
	}

	if (alternative != NULL)
	{
		if (alternativeParent != NULL)
		{
			alternative->left = index->left;
			alternative->right = index->right;
		}
		else
		{
			if (compare(alternative+1, key) < 0)
			{
				alternative->right = index->right;
			}
			else
			{
				alternative->left = index->left;
			}
		}
	}

	rootKey = malloc(size);
	memcpy(rootKey, binaryTree->root + 1, size);

	if (parent != NULL)
	{
		if (compare(parent+1, key) > 0)
		{
			parent->left = alternative;
		}
		else
		{
			parent->right = alternative;
		}
	}
	else
	{
		binaryTree->root = alternative;
	}

	if (index != NULL)
	{
		free(index);
		index = NULL;
	}

	binaryTree->length--;
	if (binaryTree->root != NULL)
	{
		if (compare(key, rootKey) < 0 || compare(binaryTree->root+1, rootKey) < 0)
		{
			binaryTree->balance++;
		}
		else
		{
			binaryTree->balance--;
		}
	}

	if (rootKey != NULL)
	{
		free(rootKey);
	}

	return index;
}

/*
*	명칭 : MakeBalance
*	기능 : 밸런스를 조정한다.
*	출력 : 없음
*	입력 : 없음
*/
void MakeBalance(BinaryTree* binaryTree, size_t size) {
	void(*keys);
	Long count;

	MakeKeys(binaryTree, &keys, &count, size);
	BinaryTree_DeleteAllItems(binaryTree);
	MakeTree(binaryTree, keys, count, size);

	if (keys != NULL)
	{
		free(keys);
	}
}

/*
*	명칭 : MakeKeys
*	기능 : 키들을 만든다.
*	출력 : 키들, 개수
*	입력 : 없음
*/
void MakeKeys(BinaryTree* binaryTree, void* (*keys), Long* count, size_t size) {
	Long index = 0;
	
	*count = 0;
	(*keys) = calloc(binaryTree->length, size);
	Node_MakeKeys(binaryTree->root, (*keys), count, &index, size);
}

/*
*	명칭 : Node_MakeKeys
*	기능 : 노드를 순회하며 키들을 만든다.
*	출력 : 키들, 개수, 첨자
*	입력 : 없음
*/
void Node_MakeKeys(BinaryNode* node, void(*keys), Long* count, Long* index, size_t size) {
	if (node != NULL)
	{
		Node_MakeKeys(node->left, keys, count, index, size);
		memcpy(((char*)keys) + (*index * size), node + 1, size);
		(*index)++;
		(*count)++;
		Node_MakeKeys(node->right, keys, count, index, size);
	}
}

/*
*	명칭 : BinaryTree_DeleteAllItems
*	기능 : 모든 항목들을 지운다.
*	출력 : 없음
*	입력 : 없음
*/
void BinaryTree_DeleteAllItems(BinaryTree* binaryTree) {
	Node_DeleteAllItems(binaryTree->root);
	binaryTree->root = NULL;
	binaryTree->length = 0;
	binaryTree->balance = 0;
}

/*
*	명칭 : Node_DeleteAllItems
*	기능 : 노드를 순회하며 항목들을 지운다.
*	출력 : 없음
*	입력 : 없음
*/
void Node_DeleteAllItems(BinaryNode* node) {
	if (node != NULL)
	{
		Node_DeleteAllItems(node->left);
		Node_DeleteAllItems(node->right);
		free(node);
	}
}

/*
*	명칭 : MakeTree
*	기능 : 트리를 만든다.
*	출력 : 없음
*	입력 : 키들, 개수
*/
void MakeTree(BinaryTree* binaryTree, void(*keys), Long count, size_t size) {
	Long remainder;

	binaryTree->root = Node_MakeTree(keys, 0, count - 1, size);
	binaryTree->length = count;
	remainder = count % 2;
	if (remainder == 0)
	{
		binaryTree->balance = 1;
	}
	else
	{
		binaryTree->balance = 0;
	}
}

/*
*	명칭 : Node_MakeTree
*	기능 : 노드를 순회하며 만든다.
*	출력 : 위치
*	입력 : 낮은 첨자, 높은 첨자
*/
BinaryNode* Node_MakeTree(void(*keys), Long low, Long high, size_t size) {
	Long middle;
	BinaryNode* node = NULL;

	if (low <= high)
	{
		middle = (low + high) / 2;
		node = (BinaryNode*)malloc(sizeof(BinaryNode) + size);
		memcpy(node + 1, ((char*)keys) + (middle * size), size);
		node->left = Node_MakeTree(keys, low, middle - 1, size);
		node->right = Node_MakeTree(keys, middle + 1, high, size);
	}

	return node;
}


/*
*	명칭 : BinaryTree_GetAt
*	기능 : 위치의 키값을 추출한다.
*	출력 : 키
*	입력 : 위치
*/
void BinaryTree_GetAt(BinaryTree* binaryTree, BinaryNode* node, void* key, size_t size) {
	memcpy(key, node + 1, size);
}

/*
*	명칭 : BinaryTree_Destroy
*	기능 : 트리를 지운다.
*	출력 : 없음
*	입력 : 없음
*/
void BinaryTree_Destroy(BinaryTree* binaryTree) {
	Node_Destroy(binaryTree->root);
}

/*
*	명칭 : Node_Destroy
*	기능 : 노드를 순회하며 지운다.
*	출력 : 없음
*	입력 : 없음
*/
void Node_Destroy(BinaryNode* node) {
	if (node != NULL)
	{
		Node_Destroy(node->left);
		Node_Destroy(node->right);
		free(node);
	}
}
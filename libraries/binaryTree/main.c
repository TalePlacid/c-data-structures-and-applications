#include "BinaryTree.h"

#include <stdio.h>

#pragma warning(disable:4996)

void ShowTree(BinaryTree* binaryTree, void (*print)(void* Long));
void Node_ShowTree(BinaryNode* node, Long level, void (*print)(void*, Long));
int Compare(void* one, void* other);
void Print(void *key, Long level);

int main(int argc, char* argv[]) {
	BinaryTree binaryTree;
	Long key;
	BinaryNode* index;
	Long ret;

	//1. Create
	Create(&binaryTree);

	//2~9 Insert
	key = 100;
	index = Insert(&binaryTree, &key, sizeof(Long), Compare);
	GetAt(&binaryTree, index, &ret, sizeof(Long));
	printf("%ld\n", ret);

	key = 50;
	index = Insert(&binaryTree, &key, sizeof(Long), Compare);
	GetAt(&binaryTree, index, &ret, sizeof(Long));
	printf("%ld\n", ret);

	key = 150;
	index = Insert(&binaryTree, &key, sizeof(Long), Compare);
	GetAt(&binaryTree, index, &ret, sizeof(Long));
	printf("%ld\n", ret);

	key = 30;
	index = Insert(&binaryTree, &key, sizeof(Long), Compare);
	GetAt(&binaryTree, index, &ret, sizeof(Long));
	printf("%ld\n", ret);

	key = 130;
	index = Insert(&binaryTree, &key, sizeof(Long), Compare);
	GetAt(&binaryTree, index, &ret, sizeof(Long));
	printf("%ld\n", ret);

	key = 140;
	index = Insert(&binaryTree, &key, sizeof(Long), Compare);
	GetAt(&binaryTree, index, &ret, sizeof(Long));
	printf("%ld\n", ret);

	key = 160;
	index = Insert(&binaryTree, &key, sizeof(Long), Compare);
	GetAt(&binaryTree, index, &ret, sizeof(Long));
	printf("%ld\n", ret);

	key = 170;
	index = Insert(&binaryTree, &key, sizeof(Long), Compare);
	GetAt(&binaryTree, index, &ret, sizeof(Long));
	printf("%ld\n\n", ret);

	//10. Search
	key = 130;
	index = Search(&binaryTree, &key, Compare);
	GetAt(&binaryTree, index, &ret, sizeof(Long));
	printf("%ld\n\n", ret);

	//11~13. Delete
	key = 50;
	index = Delete(&binaryTree, &key, sizeof(Long), Compare);
	if (index == NULL)
	{
		printf("지워졌습니다\n");
	}

	key = 100;
	index = Delete(&binaryTree, &key, sizeof(Long), Compare);
	if (index == NULL)
	{
		printf("지워졌습니다\n");
	}

	key = 170;
	index = Delete(&binaryTree, &key, sizeof(Long), Compare);
	if (index == NULL)
	{
		printf("지워졌습니다\n");
	}
	printf("\n");

	//14. MakeBalance
	MakeBalance(&binaryTree, sizeof(Long));
	ShowTree(&binaryTree, Print);

	//15.Destroy
	Destroy(&binaryTree);

	return 0;
}

/*
*	명칭 : Compare
*	기능 : 두 정수를 비교한다.
*	출력 : 반환값
*	입력 : 하나, 다른
*/
int Compare(void* one, void* other) {
	Long* one_ = (Long*)one;
	Long* other_ = (Long*)other;
	int ret;

	if (*one_ > *other_)
	{
		ret = 1;
	}
	else if (*one_ == *other_)
	{
		ret = 0;
	}
	else
	{
		ret = -1;
	}

	return ret;
}

/*
*	명칭 : ShowTree
*	기능 : 트리를 화면출력한다.
*	출력 : 없음
*	입력 : 없음
*/
void ShowTree(BinaryTree* binaryTree, void (*print)(void*, Long)) {
	printf("사용량 : %ld, 밸런스 %ld\n", binaryTree->length, binaryTree->balance);
	Node_ShowTree(binaryTree->root, 1, print);
}

/*
*	명칭 : Node_ShowTree
*	기능 : 노드를 순회하며 키값을 화면출력한다.
*	출력 : 없음
*	입력 : 레벨
*/
void Node_ShowTree(BinaryNode* node, Long level, void (*print)(void*, Long)) {
	if (node != NULL)
	{
		print(node + 1, level);
		Node_ShowTree(node->left, level + 1, print);
		Node_ShowTree(node->right, level + 1, print);
	}
}

/*
*	명칭 : Print
*	기능 : 키값을 화면출력한다.
*	출력 : 없음
*	입력 : 키,레벨
*/
void Print(void* key, Long level) {
	Long key_ = *(Long*)key;

	printf("레벨%ld : %ld\n", level, key_);
}
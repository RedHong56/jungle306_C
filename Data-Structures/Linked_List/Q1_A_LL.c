//////////////////////////////////////////////////////////////////////////////////

/* CE1007/CZ1007 Data Structures
Lab Test: Section A - Linked List Questions
Purpose: Implementing the required functions for Question 1 */

//////////////////////////////////////////////////////////////////////////////////

#include <stdio.h>
#include <stdlib.h>

//////////////////////////////////////////////////////////////////////////////////

typedef struct _listnode{ // 자기참조(Self-reference)를 위해 구조체에 태그 이름(_listnode)을 붙임
	int item;
	struct _listnode *next; // 다음 노드를 가리키는 포인터 (주소값 저장)
} ListNode;			// You should not change the definition of ListNode

//노드(구조체): 인트 아이템(밸류)와 다음 리스트 노드의 주소값이 담긴다

typedef struct _linkedlist{
	int size; // 현재 연결 리스트의 노드 개수를 저장
	ListNode *head; // 첫 번째 노드(헤드)의 주소를 가리킴
} LinkedList;			// You should not change the definition of LinkedList


///////////////////////// function prototypes ////////////////////////////////////

//You should not change the prototype of this function
//함수들 선언
int insertSortedLL(LinkedList *ll, int item); //삽입( )

void printList(LinkedList *ll);
void removeAllItems(LinkedList *ll);
ListNode *findNode(LinkedList *ll, int index);
int insertNode(LinkedList *ll, int index, int value);
int removeNode(LinkedList *ll, int index);


//////////////////////////// main() //////////////////////////////////////////////

int main()
{
	LinkedList ll; //링크드 리스트 생성
	int c, i, j;
	c = 1;

	//Initialize the linked list 1 as an empty linked list

	//////////////////////// 내가 보기에 이거 초기화 부분 중요함////////////////////////////////////////////
	ll.head = NULL; //초기화
	ll.size = 0;

	printf("1: Insert an integer to the sorted linked list:\n");
	printf("2: Print the index of the most recent input value:\n");
	printf("3: Print sorted linked list:\n");
	printf("0: Quit:");

	while (c != 0)
	{
		printf("\nPlease input your choice(1/2/3/0): ");
		scanf("%d", &c);

		switch (c)
		{
		case 1:
			printf("Input an integer that you want to add to the linked list: ");
			scanf("%d", &i);
			j = insertSortedLL(&ll, i);
			printf("The resulting linked list is: ");
			printList(&ll);
			break;
		case 2:
			printf("The value %d was added at index %d\n", i, j);
			break;
		case 3:
			printf("The resulting sorted linked list is: ");
			printList(&ll);
			break;
		case 0:
			removeAllItems(&ll);
			break;
		default:
			printf("Choice unknown;\n");
			break;
		}


	}
	return 0;
}

//////////////////////////////////////////////////////////////////////////////////
//여기 하면 됨
int insertSortedLL(LinkedList *ll, int item) // input (&ll , i)
{
	ListNode *cur; // 이 두개의 노드는 항상 힙(동적)에서 놀기때문에
	// 1. 헤드가 없는 리스트라면 첫 노드를 insert 함수를 통해 만든다
	if (ll->head == NULL){
		insertNode(ll, 0, item); // list , index , item
	}
	else{
		int index=0;
		cur = ll->head;
		// 2.0 생성하려는 노드가 어느 index인지 계산
		while (cur != NULL && (cur->item) < item){
			cur = cur->next;
			index++;
		}
		// while(cur->next!=NULL) : cur (마지막노드 멈춤)
		// while(cur!=NULL) : cur (NULL에서 멈춤)
			// 3. 이때 같은 item 값이 있다면 return 0; 한다
		if(cur != NULL && cur->item == item)
			return -1;
		// 4. 그게 아니라면 위치에 맞게 insert 함수로 노드를 만들어 준다.
		if(insertNode(ll, index,item) == 0)
			return index;
		return -1;
	}
}

// 두 번째 (노 최적화)
// ListNode *pre= NULL ,*cur=ll->head;
// int index = 0; // 삽입 인덱스 반환, 추적용 ////////////////////////////// GPT

// // 1. 아이템 값을 받아서 노드를 생성
// ListNode *node= malloc(sizeof(ListNode)); //포인터 변수에 동적 할당 //노드의 인덱스를 표현하는것이 아님
// if (node== NULL) return -1; // 메모리 실패 대비

// node->item = item;
// node->next = NULL; //기본은 NULL로 노드 만들기

// // 2. 그 노드를 리스트 안에서 올바른 위치에 연결(즉, 정렬)
// // 리스트가 비어 있으면 첫 노드로 설정
// if (ll->head == NULL){ 
// 	ll->head = node; 
// 	ll->size++;
// 	return 0; // 첫 번째 인덱스에 삽입
// }
// //리스트가 비어 있지 않을때도 갱신

// // 정렬
// while (cur != NULL && cur ->item < item){
// 	pre = cur; // cur의 발자취 남기기
// 	cur  = cur -> next; // CUR 한칸 점프
// 	index ++;
// }
// //중복 값 삽입 X
// if(cur != NULL && cur ->item == item){ 
// 	return -1;
// }

// // 맨 앞에 삽입(가장 작은 값이기에 )
// if (pre == NULL) {
// 	node->next = ll->head;
// 	ll->head = node;
// 	return 0;
// } 
// // 중간이나 끝에 삽입
// node->next = cur;   // 새 노드가 현재 노드를 가리키게 함
// pre->next = node;   // 이전 노드가 새 노드를 가리키게 함 

// // 3. 리스트 크기 업데이트
// ll->size ++;
// return index;


// // 첫 트라이
// // 1. 아이템 값을 받아서 노드를 생성

// ///// 이건 스택에 생기는 임시 변수기 때문에 함수가 끝나면 자동으로 사라짐 malloc으로 힙에 동적 할당 해야함
// ListNode node_1; // 구조체 변수 생성
// node_1.item = item; // item 전달
// ///// 리스트 연결할때 next가 중요함 삽입 위치가 어디든 기존 노드들과 링크 되어야 함
// // node_1.next 아직 비어있음

// // 2. 그 노드를 리스트 안에서 올바른 위치에 연결
// ///// ll->head 는 ListNode를 가리키는 포인터인데 node_1은 구조체 그 자체라 주소가 아닌 값을 넣은거라 타입이 맞지 않음
// ll->head = node_1;

// // 3. 리스트 크기 업데이트
// ll->size += 1; //노드의 갯수 추가

///////////////////////////////////////////////////////////////////////////////////

void printList(LinkedList *ll){

	ListNode *cur;
	if (ll == NULL)
		return;
	cur = ll->head;

	if (cur == NULL)
		printf("Empty");
	while (cur != NULL)
	{
		printf("%d ", cur->item);
		cur = cur->next;
	}
	printf("\n");
}

void removeAllItems(LinkedList *ll)
{
	ListNode *cur = ll->head;
	ListNode *tmp;

	while (cur != NULL){
		tmp = cur->next;
		free(cur);
		cur = tmp;
	}
	ll->head = NULL;
	ll->size = 0;
}

ListNode *findNode(LinkedList *ll, int index){

	ListNode *temp;

	if (ll == NULL || index < 0 || index >= ll->size)
		return NULL;

	temp = ll->head;

	if (temp == NULL || index < 0)
		return NULL;

	while (index > 0){
		temp = temp->next;
		if (temp == NULL)
			return NULL;
		index--;
	}

	return temp;
}

int insertNode(LinkedList *ll, int index, int value){

	ListNode *pre, *cur;

	if (ll == NULL || index < 0 || index > ll->size + 1)
		return -1;

	// If empty list or inserting first node, need to update head pointer
	if (ll->head == NULL || index == 0){
		cur = ll->head;
		ll->head = malloc(sizeof(ListNode));
		ll->head->item = value;
		ll->head->next = cur;
		ll->size++;
		return 0;
	}


	// Find the nodes before and at the target position
	// Create a new node and reconnect the links
	if ((pre = findNode(ll, index - 1)) != NULL){
		cur = pre->next;
		pre->next = malloc(sizeof(ListNode));
		pre->next->item = value;
		pre->next->next = cur;
		ll->size++;
		return 0;
	}

	return -1;
}

int removeNode(LinkedList *ll, int index){

	ListNode *pre, *cur;

	// Highest index we can remove is size-1
	if (ll == NULL || index < 0 || index >= ll->size)
		return -1;

	// If removing first node, need to update head pointer
	if (index == 0){
		cur = ll->head->next;
		free(ll->head);
		ll->head = cur;
		ll->size--;

		return 0;
	}

	// Find the nodes before and after the target position
	// Free the target node and reconnect the links
	if ((pre = findNode(ll, index - 1)) != NULL){

		if (pre->next == NULL)
			return -1;

		cur = pre->next;
		pre->next = cur->next;
		free(cur);
		ll->size--;
		return 0;
	}

	return -1;
}

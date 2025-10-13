//////////////////////////////////////////////////////////////////////////////////

/* CE1007/CZ1007 Data Structures
Lab Test: Section A - Linked List Questions
Purpose: Implementing the required functions for Question 2 */

//////////////////////////////////////////////////////////////////////////////////

#include <stdio.h>
#include <stdlib.h>

//////////////////////////////////////////////////////////////////////////////////

typedef struct _listnode
{
	int item;
	struct _listnode *next;
} ListNode;			// You should not change the definition of ListNode

typedef struct _linkedlist
{
	int size;
	ListNode *head;
} LinkedList;			// You should not change the definition of LinkedList


//////////////////////// function prototypes /////////////////////////////////////

// You should not change the prototype of this function
void alternateMergeLinkedList(LinkedList *ll1, LinkedList *ll2);

void printList(LinkedList *ll);
void removeAllItems(LinkedList *ll);
ListNode *findNode(LinkedList *ll, int index);
int insertNode(LinkedList *ll, int index, int value);
int removeNode(LinkedList *ll, int index);


//////////////////////////// main() //////////////////////////////////////////////

int main()
{
	LinkedList ll1, ll2;
	int c, i, j;
	c = 1;
	//Initialize the linked list 1 as an empty linked list
	ll1.head = NULL;
	ll1.size = 0;

	//Initialize the linked list 2 as an empty linked list
	ll2.head = NULL;
	ll2.size = 0;

	printf("1: Insert an integer to the linked list 1:\n");
	printf("2: Insert an integer to the linked list 2:\n");
	printf("3: Create the alternate merged linked list:\n");
	printf("0: Quit:\n");

	while (c != 0)
	{
		printf("Please input your choice(1/2/3/0): ");
		scanf("%d", &c);

		switch (c)
		{
		case 1:
			printf("Input an integer that you want to add to the linked list 1: ");
			scanf("%d", &i);
			j = insertNode(&ll1, ll1.size, i);
			printf("Linked list 1: ");
			printList(&ll1);
			break;
		case 2:
			printf("Input an integer that you want to add to the linked list 2: ");
			scanf("%d", &i);
			j = insertNode(&ll2, ll2.size, i);
			printf("Linked list 2: ");
			printList(&ll2);
			break;
		case 3:
		    printf("The resulting linked lists after merging the given linked list are:\n");
			alternateMergeLinkedList(&ll1, &ll2); // You need to code this function
			printf("The resulting linked list 1: ");
			printList(&ll1);
			printf("The resulting linked list 2: ");
			printList(&ll2);
			removeAllItems(&ll1);
			removeAllItems(&ll2);
			break;
		case 0:
			removeAllItems(&ll1);
			removeAllItems(&ll2);
			break;
		default:
			printf("Choice unknown;\n");
			break;
		}
	}
	return 0;
}

//////////////////////////////////////////////////////////////////////////////////

void alternateMergeLinkedList(LinkedList *ll1, LinkedList *ll2) // void 이기에 return 1; 이런식으로 안하고 return;으로 종료하기
{
	//함수 활용 version
	if(ll1->head == NULL || ll2->head == NULL){
		return;
	}
	ListNode *temp, *cur= ll1->head;
	// 반복 조건은? 1번의 현재 갯수 만큼으로 추가되면서 바뀌기에 한번 저장하고 그만 큼 반복
	int i, index= 1, times = ll1->size;
	
	//case 2: 2번 리스트가 더 길때
	for (i = 0; i < times; i++)
	{
		//case 1: 1번 리스트가 더 길거나 같을때
		if (ll2->size == 0)
		{
			return;
		}
		//1. 2번의 헤드의 값을 1번에 인서트
		insertNode(ll1,index,ll2->head->item);
		//2. 2번 헤드 remove 반복
		removeNode(ll2, 0);
		index += 2;
	}
	return;
}

/////////////////// GPT 최적화 - index, i 를 한번에 사용할 수 있는 코드/////////////////////////////////////////////////////////
// void alternateMergeLL(LinkedList *ll1, LinkedList *ll2) {
//     int i = 1; // 삽입 인덱스
//     while (ll2->head != NULL && i < ll1->size * 2) {
//         insertNode(ll1, i, ll2->head->item);
//         removeNode(ll2, 0);
//         i += 2;
//     }
// }

/////////////////// 직접 연결로 작성한 코드는 속도는 빠르지만 안정성, 가독성 면에서 함수를 쓴 버전보다 떨어진다/////////////////////////
// // 처음 작성한 코드
// 	int loop = ll1->size, i; // 반복문 재료들
// 	// 구현 목표: (1번 리스트 -> 2번 리스트) 반복하여 1번리스트에 기록 (if 1번 리스트가 더 길거나 같다면 2번리스트가 비게 되고) else: 2번 리스트에 노드가 남아 있는다
// 	ListNode *cur, *temp;
// 	if (ll1->head ==NULL || ll2->head ==NULL){
// 		return;
// 	}
// 	cur = ll1->head;
// 	while(cur != NULL){		//4. 1번의 cur->next가 null이면 종료 - 기저조건 느낌
// 		//1. 1번 리스트의 노드를 읽는다
// 		temp = cur->next; // 원래 1번 리스트의 다음 노드를 기록하기 위해

// 			if (ll2->size == 0){
// 				ll2->head = NULL;
// 				return;
// 			}
			
// 			//2. 2번의 헤드를 1번에 삽입
// 			cur->next = ll2->head;
// 			//3. 2번의 헤드를 변경
// 			ll2->head = ll2->head->next; //헤드 변경	
// 			ll2->size --;
// 			//5. 삽입된 2번 노드가 1번을 가리키게
// 			cur->next->next = temp; 
// 			//6. 삽입되기전 다음 노드에서 같은 작업 반복하기 위해 cur 갱신 점프
// 			cur = temp; //종료되는 조건은  원래의 다음노드가 없으면?
// 		}

// 	return;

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

int insertNode(LinkedList *ll, int index, int value){ // 밸류는 사이즈임

	ListNode *pre, *cur;

	if (ll == NULL || index < 0 || index > ll->size + 1) // 리스트가 비어 있거나 / 인덱스가 0보다 작거나(삽입하려는 인덱스가 음수) / 인덱스가 리스트의 사이즈보다 크면 에러(리스트 크기보다 큰 인덱스를 접근하면)
		return -1;

	// If empty list or inserting first node, need to update head pointer
	// 첫 노드 일 경우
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

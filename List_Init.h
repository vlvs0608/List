#ifndef LIST_INIT_H
#define LIST_INIT_H
#define POISON 666
#define START_LEN 16

typedef struct
{
    int * deita;
    int * next;
    int * pref;
    int capacity;
    size_t size;
    int first_free;
    int head;
    int tail;
}List;

void Create_List( List * list );
void Insert_Value( List * list, int value, int position );
void Change_Next_Pref( List * list, int position, int real_index );
int Find_Free( List * list );
void Print_List( List * list );
void Remove_Value( List * list, int position );
void Destroy_List( List * list );
int Find_Used_Elems( List * list, int * used );
void Change_Head_Tail( List * list );
int Find_Position( List * list, int position );
void Insert_Before( List * list, int value );
void Insert_After( List * list, int value );

#endif

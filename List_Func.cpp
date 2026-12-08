#include <stdio.h>
#include <stdlib.h>
#include "List_Init.h"
#include "Error_Codes.h"

void Create_List( List * list )
{
    list->capacity = START_LEN;
    list->size     = 0;
    list->first_free = 1;

    list->deita = ( int * )calloc( START_LEN, sizeof( int ) );
    list->next = (int * )calloc( START_LEN, sizeof(int) );
    list->pref = (int * )calloc( START_LEN, sizeof(int) );

    if( list->deita == NULL || list->next == NULL || list->pref == NULL )
    {
        fprintf( stderr, "Ошибка инициализации массива " );
        return;
    }

    list->deita[0] = POISON;
    list->next[0] = 0;
    list->pref[0] = 0;

    for( int i = 1; i < list->capacity; i++ )
    {
        list->pref[i] = -1;
        if( i == list-> capacity - 1 )
            list->next[i] = -1;
        else
            list->next[i] = i + 1;
    }

    Change_Head_Tail( list );
}

void Insert_Value( List * list, int value, int position )  //  InsertBefore InsertAfter
{
    int n = Find_Free( list );

    list->deita[n] = value;

    Change_Next_Pref( list, position, n );

    Change_Head_Tail( list );

    list->size++;
}

void Change_Next_Pref( List * list, int position, int real_index )
{
    int n = 0;
    for( int i = 1; i < position; i++)
        n = list->next[n];

    int t = list->next[n];
    list->next[n] = real_index;
    list->pref[real_index] = n;
    list->next[real_index] = t;
    list->pref[t]= real_index;
}

int Find_Free( List * list )
{
    int n = list->first_free;
    if( n == -1 )
    {
        printf( "Нет свободных мест\n" );
        return -1;
    }

    list->first_free = list->next[n];
    return n;
}

void Print_List( List * list )
{
    int i = 0;
    do
    {
        printf( "%d; ", list->deita[list->next[i]] );
        i = list->next[i];
    } while ( list->next[i] != 0 );
}

void Remove_Value( List * list, int position )
{
    int n = Find_Position( list, position );

    int t = list->next[n];
    int p = list->pref[n];
    list->next[p] = t;
    list->pref[t] = p;

    list->deita[n] = 0;
    list->next[n] = list->first_free;
    list->pref[n] = -1;
    list->first_free = n;

    Change_Head_Tail( list );

    list->size--;
}

void Destroy_List( List * list )
{
    free( list->deita );
    free( list->next );
    free( list->pref);
}

int Find_Used_Elems( List * list, int * used )
{
    int used_idx = 0;
    int used_elem = 0;
    do
    {
        used[used_idx] = used_elem;
        used_idx++;
        used_elem = list->next[used_elem];
    } while( used_elem != 0 && used_idx < START_LEN );

    return used_idx;
}

void Change_Head_Tail( List * list )
{
    list->head = list->pref[0];
    list->tail = list->next[0];
}

int Find_Position( List * list, int position )
{
    int n = 0;
    for( int i = 0; i < position; i++ )
        n = list->next[n];
    return n;
}

void Insert_Before( List * list, int value )
{
    Insert_Value( list, value, 1 );
}

void Insert_After( List * list, int value )
{
    int position = list->size + 1;
    Insert_Value( list, value, position );
}

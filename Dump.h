#ifndef DUMP_H
#define DUMP_H
#include "List_Init.h"
#include "Error_Codes.h"

void Dump_List( List * list, const char * dot_name );
void Print_Dump( List * list, FILE * dot, Error * errs, int err_count );
void Print_Next( List * list, FILE * dot );
void Print_Prev( List * list, FILE * dot );
void Dump_List_Png( List * list, const char * dot_name, const char * png_name );
void Print_Verify( FILE * dot, Error * errs, int err_count );
FILE * File_Open( const char * filename);
const char * Identify_Status( List * list, int idx, Error * errs, int err_count );
char * Choose_Color( const char * status );
void Print_Table( List * list, FILE * dot, Error * errs, int err_count );
void Print_Error( FILE * dot, Error * errs, int err_count );
void Print_Head_Tail( List * list, FILE * dot );

#endif

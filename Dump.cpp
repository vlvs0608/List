#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "List_Init.h"
#include "Dump.h"
#include "Error_Codes.h"

void Dump_List( List * list, const char * dot_name )
{
    FILE * dot = File_Open( dot_name );

    fprintf( dot,
        "digraph List {\n"
        "   rankdir=TB;\n"
        "   bgcolor=\"#0D1117\";\n  nodesep=0.6;\n  ranksep=1.0;\n  splines=ortho;\n"
        "   node [shape=plaintext, fontcolor=\"white\", fontsize=14];\n"
        "   edge [fontsize=11, fontcolor=\"white\"];\n\n" );

    Error errs[MAX_ERRORS];
    int err_count = List_Verify( list, errs );
    Print_Verify( dot, errs, err_count );

    Print_Table( list, dot, errs, err_count );

    fprintf( dot, "   subgraph cluster_graph {\n" );
    Print_Dump( list, dot, errs, err_count );
    Print_Next( list, dot );
    Print_Prev( list, dot );
    Print_Error( dot, errs, err_count );
    Print_Head_Tail( list, dot );
    fprintf( dot, "   }\n" );

    fprintf( dot, "}\n" );

    fclose( dot );
}

void Print_Dump( List * list, FILE * dot, Error * errs, int err_count )
{
    for( int i = 0; i < list->capacity; i++ )
    {
        const char * status = Identify_Status( list, i, errs, err_count );
        char * col = Choose_Color( status );

        fprintf( dot,
            "       node_%d [shape=box, style=\"rounded,filled\", fillcolor=\"%s\", "
            "fontcolor=\"white\", label=<\n"
            "         <TABLE BORDER=\"0\" CELLBORDER=\"0\" CELLSPACING=\"0\">\n"
            "           <TR><TD><B>Index: %d</B></TD></TR>\n"
            "           <TR><TD>Data: %d</TD></TR>\n"
            "           <TR><TD>Next: %d | Prev: %d</TD></TR>\n"
            "         </TABLE>>];\n",
            i, col, i, list->deita[i], list->next[i], list->pref[i] );
    }

    fprintf( dot, "       { rank=same;\n" );
    for( int i = 0; i < list->capacity; i++ )
        fprintf( dot, "           node_%d;\n", i );
    fprintf( dot, "       }\n" );

    for( int i = 0; i < list->capacity - 1; i++ )
        fprintf( dot, "       node_%d -> node_%d [style=invis, weight=100];\n", i, i + 1 );
}

void Print_Next( List * list, FILE * dot )
{
    for( int i = 1; i < list->capacity; i++ )
    {
        if( list->next[i] != -1 )
        {
        int to = list->next[i];

        fprintf( dot,
            "       node_%d -> node_%d[color=\"#39D353\", penwidth=1, constraint=false, "
            "xlabel=\"next\", fontcolor=\"#39D353\"];\n", i, to );
        }
    }
}

void Print_Prev( List * list, FILE * dot )
{
    for( int i = 1; i < list->capacity; i++ )
    {
        if( list->pref[i] != -1 )
        {
        int to = list->pref[i];

        fprintf( dot,
            "       node_%d -> node_%d [color=\"#58A6FF\", style=dashed, penwidth=1, constraint=false, "
            "xlabel=\"prev\", fontcolor=\"#58A6FF\"];\n", i, to );
        }
    }
}

void Dump_List_Png( List * list, const char * dot_name, const char * png_name )
{
    Dump_List( list, dot_name );

    char cmd[1024] = {};
    snprintf( cmd, sizeof( cmd ), "dot -Tpng \"%s\" -o \"%s\"", dot_name, png_name );

    if( system( cmd ) != 0 )
        fprintf( stderr, "Error of create PNG" );
}

void Print_Verify( FILE * dot, Error * errs, int err_count )
{
    fprintf( dot,
        "   verify_node [shape=plaintext, label=<\n"
        "     <TABLE BORDER=\"1\" CELLBORDER=\"1\" CELLSPACING=\"0\" CELLPADDING=\"4\" COLOR=\"#F85149\">\n"
        "       <TR><TD BGCOLOR=\"#161B22\" COLSPAN=\"3\"><FONT COLOR=\"#F85149\"><B>VERIFY: %d error</B></FONT></TD></TR>\n"
        "       <TR><TD BGCOLOR=\"#161B22\"><FONT COLOR=\"#58A6FF\"><B>Code</B></FONT></TD>\n"
        "           <TD BGCOLOR=\"#161B22\"><FONT COLOR=\"#58A6FF\"><B>Index</B></FONT></TD>\n"
        "           <TD BGCOLOR=\"#161B22\"><FONT COLOR=\"#58A6FF\"><B>Message</B></FONT></TD></TR>\n",
        err_count );

    for( int i = 0; i < err_count; i++ )
    {
        fprintf( dot,
            "       <TR><TD><FONT COLOR=\"#F85149\">%d</FONT></TD>\n"
            "           <TD><FONT COLOR=\"#C9D1D9\">%d</FONT></TD>\n"
            "           <TD><FONT COLOR=\"#C9D1D9\">%s</FONT></TD></TR>\n",
            (int)errs[i].code, errs[i].idx, errs[i].err_message );
    }

    fprintf( dot, "     </TABLE>>];\n" );
}

FILE * File_Open( const char * filename)
{
    if( filename == NULL)
    {
        printf("Такого файла не существует");
        return NULL;
    }
    FILE * file_ptr = fopen( filename , "w");

    if( file_ptr == NULL)
    {
        printf("Ошибка чтения файла");
        return NULL;
    }

    return file_ptr;
}

const char * Identify_Status( List * list, int idx, Error * errs, int err_count )
{
   for( int i = 0; i < err_count; i++ )
        if( errs[i].idx == idx )
            return "ERROR";

    if( list->pref[idx] == -1 )
        return "FREE";

    return "USED";
}

char * Choose_Color( const char * status )
{
    if( strcmp( status, "USED"  ) == 0 ) return "#008B8B";
    if( strcmp( status, "FREE"  ) == 0 ) return "#2E8B57";
    if( strcmp( status, "ERROR" ) == 0 ) return "#B22222";
}

void Print_Table( List * list, FILE * dot, Error * errs, int err_count )
{
    fprintf( dot,
        "   table_node [shape=plaintext, label=<\n"
        "     <TABLE BORDER=\"1\" CELLBORDER=\"1\" CELLSPACING=\"0\" CELLPADDING=\"4\" COLOR=\"#30363D\">\n"
        "       <TR><TD BGCOLOR=\"#161B22\"><FONT COLOR=\"#58A6FF\"><B>Index</B></FONT></TD>\n"
        "           <TD BGCOLOR=\"#161B22\"><FONT COLOR=\"#58A6FF\"><B>Data</B></FONT></TD>\n"
        "           <TD BGCOLOR=\"#161B22\"><FONT COLOR=\"#58A6FF\"><B>Next</B></FONT></TD>\n"
        "           <TD BGCOLOR=\"#161B22\"><FONT COLOR=\"#58A6FF\"><B>Prev</B></FONT></TD>\n"
        "           <TD BGCOLOR=\"#161B22\"><FONT COLOR=\"#58A6FF\"><B>Status</B></FONT></TD></TR>\n" );

    for( int i = 0; i < list->capacity; i++ )
    {
        const char * status = Identify_Status( list, i, errs, err_count );
        char * col = Choose_Color( status );
        fprintf( dot,
            "       <TR><TD><FONT COLOR=\"%s\">%d</FONT></TD>\n"
            "           <TD><FONT COLOR=\"%s\">%d</FONT></TD>\n"
            "           <TD><FONT COLOR=\"%s\">%d</FONT></TD>\n"
            "           <TD><FONT COLOR=\"%s\">%d</FONT></TD>\n"
            "           <TD><FONT COLOR=\"%s\">%s</FONT></TD></TR>\n",
            col, i, col, list->deita[i], col, list->next[i], col, list->pref[i], col, status );
    }

    fprintf( dot, "     </TABLE>>];\n" );
}

void Print_Error( FILE * dot, Error * errs, int err_count )
{
    for( int i = 0; i < err_count; i++ )
    {
        fprintf( dot,
            "   err_%d [shape=box, style=\"rounded,filled\", fillcolor=\"#B22222\", fontcolor=\"white\", "
            "label=\"ERROR: %s, idx=%d\";\n]"
            "   node_%d -> err_%d [style=dotted, color=\"#F85149\"];\n",
            i, errs[i].err_message, errs[i].idx, errs[i].idx, i );
    }
}

void Print_Head_Tail( List * list, FILE * dot )
{
    fprintf( dot,
            "   head [shape=box, style=\"rounded,filled\", fillcolor=\"#A855F7\", fontcolor=\"white\", "
            "label=\"HEAD\"];\n"
            "   head -> node_%d [style=dotted, color=\"#A855F7\"];\n", list->head );

    fprintf( dot,
            "   tail [shape=box, style=\"rounded,filled\", fillcolor=\"#A855F7\", fontcolor=\"white\", "
            "label=\"Tail\"];\n"
            "   tail -> node_%d [style=dotted, color=\"#A855F7\"];\n", list->tail );
}



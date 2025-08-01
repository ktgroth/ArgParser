
#ifndef ARG_PARSER_LIBRARY_PARSER 
#define ARG_PARSER_LIBRARY_PARSER

typedef enum
{
    // VALUES
    INT     = 0,
    FLOAT,
    STRING,

    // VARIABLES
    SHORT,
    LONG,
    EQUAL,
    VOID,
} type_e;

typedef struct 
{
    type_e  type;
    union {
        long    value_l;
        double  value_d;
        char    *value_s;
    };
} arg_t;

typedef struct
{
    int     argc;
    arg_t   *argv;
} parser_t;


parser_t *init_parser();
int load_args(parser_t *parser, int argc, char **argv);
void read_arg(parser_t *parser, char *name, void *var, type_e type);

#endif


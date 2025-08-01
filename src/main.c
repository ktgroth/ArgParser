
#include <stdio.h>
#include <stdlib.h>

#include "include/parser.h"


int main(int argc, char *argv[])
{
    parser_t *parser = init_parser();
    if (!parser)
        exit(1);

    int load_status = load_args(parser, argc-1, argv+1);
    if (load_status)
        return -1;

    for (int i = 0; i < parser->argc; ++i)
    {
        switch (parser->argv[i].type)
        {
            case INT:
                printf("%ld INT\n", parser->argv[i].value_l);
                break;

            case FLOAT:
                printf("%lf FLOAT\n", parser->argv[i].value_d);
                break;

            case STRING:
                printf("%s STRING\n", parser->argv[i].value_s);
                break;

            case SHORT:
                printf("%s SHORT\n", parser->argv[i].value_s);
                break;

            case LONG:
                printf("%s LONG\n", parser->argv[i].value_s);
                break;

            case EQUAL:
                printf("%s EQUAL\n", parser->argv[i].value_s);
                break;
        }
    }

    return 0;
}


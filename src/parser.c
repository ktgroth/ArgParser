
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "include/parser.h"


parser_t *init_parser()
{
    parser_t *parser = (parser_t *)malloc(sizeof(parser_t));
    if (!parser)
    {
        perror("malloc(parser)");
        return NULL;
    }

    return parser;
}

type_e get_type(char *arg)
{
    type_e type = -1;
    size_t s = strlen(arg);

    if (arg[0] == '-')
    {
        size_t dashes = strspn(arg, "-");

        if (dashes == 1)
            type = SHORT;
        if (dashes > 1)
            type = LONG;

        if (strpbrk(arg, "="))
            type = EQUAL;

        return type;
    } else
    {
        if (strspn(arg, "0123456789") == s)
            return INT;
        if (strspn(arg, "0123456789.") == s)
            return FLOAT;
        return STRING;
    }

    return type;
}

char *get_string(char *arg, type_e type)
{
    size_t s = strlen(arg);
    size_t start = 0, end = s;

    switch (type)
    {
        case STRING:
            if (s > 2 && arg[0] == '"' && arg[end-1] == '"')
            {
                start = 1;
                end = s-1;
            }
            break;

        case SHORT:
            if (s > 1)
                start = 1;
            break;

        case LONG:
            if (s > 2)
                start = 2;
            break;

        case EQUAL:
            end = s-1;

            if (arg[start] == '-')
                start += 1;
            if (arg[start] == '-')
                start += 1;
            break;
    }

    size_t new_s = (end > start) ? end - start : 0;
    char *cleaned = (char *)malloc(new_s + 1);
    if (!cleaned)
        return NULL;

    memmove(cleaned, arg + start, new_s);

    return cleaned;
}

int load_args(parser_t *parser, int argc, char **argv)
{
    arg_t *args = (arg_t *)calloc(argc, sizeof(arg_t));
    if (!args)
    {
        perror("calloc(args)");
        return -1;
    }

    for (int i = 0; i < argc; ++i)
    {
        switch (get_type(argv[i]))
        {
            case INT:
                args[i] = (arg_t){ .type=INT, .value_l=atoll(argv[i]) };
                break;

            case FLOAT:
                args[i] = (arg_t){ .type=FLOAT, .value_d=atof(argv[i]) };
                break;

            case STRING:
                args[i] = (arg_t){ .type=STRING, .value_s=get_string(argv[i], STRING) };
                break;

            case SHORT:
                args[i] = (arg_t){ .type=SHORT, .value_s=get_string(argv[i], SHORT) };
                break;

            case LONG:
                args[i] = (arg_t){ .type=LONG, .value_s=get_string(argv[i], LONG) };
                break;

            case EQUAL:
                size_t s = strlen(argv[i]);

                char *equal_pos = strchr(argv[i], '=');
                if (equal_pos && equal_pos != argv[i] + s - 1)
                {
                    size_t len = equal_pos - argv[i];
                    char *key = malloc(len + 1);
                    strncpy(key, argv[i], len);
                    key[len] = '\0';

                    char *value = equal_pos + 1;

                    int new_argc = argc + 1;
                    char **new_argv = malloc(new_argc * sizeof(char *));
                    if (!new_argv)
                    {
                        perror("malloc(new_argv)");
                        return -1;
                    }

                    memcpy(new_argv, argv, i * sizeof(char *));
                    new_argv[i] = key;
                    new_argv[i + 1] = value;

                    memcpy(new_argv + i + 2, argv + i + 1, (argc - i - 1) * sizeof(char *));

                    argv = new_argv;
                    argc = new_argc;

                    args = realloc(args, argc * sizeof(arg_t));
                    if (!args)
                    {
                        perror("realloc(args)");
                        return -1;
                    }
                } else
                {
                    argv[i][s-1] = '\0';
                }
                --i;
                break;

            default:
                fprintf(stderr, "get_type(arg)");
                return -1;
        }
    }

    parser->argc = argc;
    parser->argv = args;

    return 0;
}

arg_t *get_arg(parser_t *parser, int i)
{
    if (parser->argc <= i)
        return NULL;

    return &parser->argv[i];
}

void read_arg(parser_t *parser, char *name, void *var, type_e type)
{
    for (int i = 0; i < parser->argc; ++i)
    {
        arg_t *arg = get_arg(parser, i);
        if (
            (arg->type == SHORT || arg->type == LONG)
            && !strcmp(parser->argv[i].value_s, name))
        {
            switch (type)
            {
                case INT:
                    long *lvalue = (long *)var;
                    *lvalue = get_arg(parser, ++i)->value_l;
                    break;

                case FLOAT:
                    double *dvalue = (double *)var;
                    *dvalue = get_arg(parser, ++i)->value_d;
                    break;

                case STRING:
                    char *svalue = (char *)var;
                    svalue = get_arg(parser, ++i)->value_s;
                    break;

                case VOID:
                    int *bvalue = (int *)var;
                    *bvalue = 1;
            }
        }
    }
}


#include <stdio.h>
#include <stdlib.h>

void removeComments(FILE *src, FILE *dest)
{
    char c, next;
    int in_string = 0;

    while ((c = fgetc(src)) != EOF)
    {
        if (c == '\"')
        {
            // toggle string detection
            fputc(c, dest);
            in_string = !in_string;
        }
        else if (!in_string && c == '/')
        {
            next = fgetc(src);
            if (next == '/')
            {
                // single line comment
                while ((c = fgetc(src)) != EOF && c != '\n')
                    ;
                fputc('\n', dest);
            }
            else if (next == '*')
            {
                // multi-line comment
                while ((c = fgetc(src)) != EOF)
                {
                    if (c == '*' && (next = fgetc(src)) == '/')
                        break;
                }
            }
            else
            {
                // not a comment, just a '/'
                fputc(c, dest);
                fputc(next, dest);
            }
        }
        else
        {
            fputc(c, dest);
        }
    }
}

int main()
{
    FILE *src, *dest;

    src = fopen("input.c", "r");
    if (src == NULL)
    {
        printf("Error: Cannot open input file!\n");
        return 1;
    }

    dest = fopen("output.c", "w");
    if (dest == NULL)
    {
        printf("Error: Cannot open output file!\n");
        fclose(src);
        return 1;
    }

    removeComments(src, dest);

    printf("Comments removed successfully! Check output.c\n");

    fclose(src);
    fclose(dest);
    return 0;
}
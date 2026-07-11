#include <read_shader.h>
#include <stdio.h>
#include <string.h>

int get_file_size(const char* file_dir)
{
    FILE *shader;
    char line[255];

    int file_size = 0;

    shader =
        fopen(file_dir, "r");
    if(shader == NULL)
    {
        printf("papi un error en leer archivo pipipi\n");
    }
    // Get file size
    while(fgets(line, sizeof(line), shader))
    {
        for(int i = 0; i < 255; i++)
        {

            if(line[i] == '\0')
            {
                break;
            }
            file_size++;
        }
    }
    return file_size;
}

char *get_shader_code(char *origin, int size)
{
    FILE *shader;
    char line[255];

    for(int i = 0; i < size; i++)
    {
        origin[i] = 0;
    }

    int last = 0;
    rewind(shader);
    while(fgets(line, sizeof(line), shader))
    {
        for(int i = 0; i < size; i++)
        {
            origin[last] = line[i];

            if(line[i] == '\0')
            {
                break;
            }
            last++;
        }
    }
    return NULL;
}

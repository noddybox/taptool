/* taptool - list or extract from ZX Spectrum TAP files

   Copyright (c) 2026 Ian Cowburn <deathstation9000@gmail.com>

   This program is free software: you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation, either version 3 of the License, or
   (at your option) any later version.                         

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of     
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the     
   GNU General Public License for more details.                       

   You should have received a copy of the GNU General Public License 
   along with this program.  If not, see <https://www.gnu.org/licenses/>.

*/
#include <stdlib.h>
#include <stdio.h>
#include <errno.h>
#include <string.h>
#include <ctype.h>

#ifndef TRUE
#define TRUE		1
#endif

#ifndef FALSE
#define FALSE		0
#endif

static const char *progname;


static const char *Basename(const char *p)
{
    const char *base = strrchr(p, '/');

    if (!base)
    {
    	base = strrchr(p, '\\');
    }

    return base ? base + 1 : p;
}


static void Usage(void)
{
    fprintf(stderr, "%s: usage %s [-x filename outfile] tapfile\n",
				    progname, progname);
    exit(EXIT_FAILURE);
}


static void SysError(const char *p)
{
    perror(p);
    exit(EXIT_FAILURE);
}


static int GetLSBWord(FILE *fp)
{
    int c1;
    int c2;

    c1 = getc(fp);
    c2 = getc(fp);

    if (c1 == EOF || c2 == EOF)
    {
	return 0;
    }

    return c1 | (c2 << 8);
}


static void Trim(char *p)
{
    size_t l = strlen(p);

    while(l && p[l - 1] == ' ')
    {
    	p[--l] = 0;
    }
}


static int Compare(const char *a, const char *b)
{
    while(*a && *b)
    {
    	if (tolower((unsigned char)*a) != tolower((unsigned char)*b))
	{
	    return FALSE;
	}

	a++;
	b++;
    }

    return *a == 0 && *b == 0;
}


static int IsValidAscii(unsigned char c)
{
    return c >= 32 && c <= 127 && c != 0x60;
}


static void Sanatise(char *filename)
{
    char *copy = malloc(strlen(filename) + 1);
    char *p;
    int first = TRUE;

    if (!copy)
    {
    	SysError("malloc");
    }

    strcpy(copy, filename);

    p = copy;

    while(*p)
    {
	unsigned char uc = (unsigned char)*p++;

    	if (IsValidAscii(uc))
	{
	    *filename++ = uc;
	}
	else
	{
	    int len = sprintf(filename, "%sCHR$(%u)", first ? "" : "+",
						      (unsigned)uc);
	    filename += len;
	}

	first = FALSE;
    }

    *filename = 0;

    free(copy);
}


int main(int argc, char *argv[])
{
    const char *filename = NULL;
    const char *outfile = NULL;
    int arg = 1;
    FILE *input = NULL;
    int len;
    int capture = 0;
    int found = FALSE;

    progname = Basename(argv[0]);

    while(arg < argc && argv[arg][0] == '-')
    {
    	switch(argv[arg][1])
	{
	    case 'x':
		if (arg < argc - 2)
		{
		    filename = argv[++arg];
		    outfile = argv[++arg];
		}
		else
		{
		    Usage();
		}
		break;

	    default:
	    	Usage();
		break;
	}

    	arg++;
    }

    if (argc - arg < 1)
    {
    	Usage();
    }

    input = fopen(argv[arg], "rb");

    if (!input)
    {
    	SysError(argv[arg]);
    }

    while((len = GetLSBWord(input)) != 0)
    {
    	if (fgetc(input) == 0 && len == 19)
	{
	    unsigned char header[17];
	    char tap_filename[1024] = {0};
	    int tap_param;
	    int tap_len;

	    fread(header, 1, 17, input);
	    fgetc(input);

	    memcpy(tap_filename, header + 1, 10);
	    Trim(tap_filename);
	    Sanatise(tap_filename);

	    tap_param = header[13] | (int)header[14] << 8;
	    tap_len = header[11] | (int)header[12] << 8;

	    if (filename)
	    {
		if (Compare(filename, tap_filename))
		{
		    capture = tap_len;
		}
		else
		{
		    capture = 0;
		}
	    }
	    else
	    {
		switch(header[0])
		{
		    case 0:
			printf("PROGRAM \"%s\"", tap_filename);

			if (tap_param >= 0x8000)
			{
			    printf(" start line %d\n", tap_param);
			}
			else
			{
			    printf("\n");
			}
			break;

		    case 1:
			printf("NUMBER ARRAY \"%s\", variable %c\n", 
					tap_filename, header[14]);
			break;

		    case 2:
			printf("CHAR ARRAY \"%s\", variable %c\n", 
					tap_filename, header[14]);
			break;

		    case 3:
			if (tap_param == 16384 && tap_len == 6912)
			{
			    printf("SCREEN$ \"%s\"\n", tap_filename);
			}
			else
			{
			    printf("CODE \"%s\", length 0x%4.4x, "
			    			"address 0x%4.4x\n",
					tap_filename,
					(unsigned)tap_len,
					(unsigned)tap_param);
			}
			break;

		    default:
			printf("INVALID TAPE HEADER\n");
			break;
		}
	    }
	}
	else
	{
	    if (capture)
	    {
	    	FILE *out = fopen(outfile, "wb");

		if (!out)
		{
		    SysError(outfile);
		}

		while(capture--)
		{
		    putc(getc(input), out);
		    len--;
		}

		fclose(out);
		getc(input);

		found = TRUE;
	    }
	    else
	    {
		fseek(input, len - 1, SEEK_CUR);
	    }
	}
    }

    if (filename && !found)
    {
    	fprintf(stderr, "%s: %s not found\n", progname, filename);
    }

    return EXIT_SUCCESS;
}

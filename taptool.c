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
#include <string.h>
#include <errno.h>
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


int main(int argc, char *argv[])
{
    const char *filename = NULL;
    const char *outfile = NULL;
    int arg = 1;
    FILE *input = NULL;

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

    return EXIT_SUCCESS;
}

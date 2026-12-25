/* xlfiltab.c - xlisp file table functions */
/*      Permission is granted for unrestricted non-commercial use       */

#include <assert.h>
#include "xlisp.h"

#ifdef FILETABLE
extern VOID gc();


int getslot()
{
    int i=0;
    
    for (; i < FTABSIZE; i++)   /* look for available slot */
    {
        if (filetab[i].fp == NULL) return i;
    }
    
    gc();   /* is this safe??????? */

    for (; i < FTABSIZE; i++) /* try again -- maybe one has been freed */
    {
        if (filetab[i].fp == NULL) return i;
    }

    xlfail("too many open files");
    
    return 0;   /* never returns */
}

#ifdef XLFILTAB_SEPARATED
void init_filetab _((void)) /* dynamic initialization of filetab for all
                               versions added 3/98. Previously it was coded
                               in two separate ways for SASC and WIN32 */
{
    filetab[0].fp = stdin;
    filetab[0].tname = "(stdin)";
    filetab[1].fp = stdout;
    filetab[1].tname = "(stdout)";
    filetab[2].fp = stderr;
    filetab[2].tname = "(console)";
/*    filetab[3].fp = NULL;
    filetab[3].tname = ""; */
}
#endif

void print_filetab(FILETABLETYPE * ft0, char * s)
{
   int i;
   FILETABLETYPE * ft;
   
   fprintf (stderr, 
         "File Table %p %s\n", ft0, s);
   for (i = 0; i < FTABSIZE; i++)
   {
      ft = &ft0 [i];
      fprintf (stderr, "%2d %p %p %s\n",
          i, ft->fp, ft->tname, (ft->tname ? ft->tname : "[null]"));
   }
}

int getfreeslot_filetab (void)
{
    int i;
    
    for (i = 3; i < FTABSIZE; i++)   /* look for available slot */
    {
        if (filetab[i].fp == NULL) return i;
    }
    
    gc();   /* is this safe??????? */

    for (i = 3; i < FTABSIZE; i++) /* try again -- maybe one has been freed */
        if (filetab[i].fp == NULL) return i;

    xlfail("too many open files");
    
    return 0;   /* never returns */
}

void setslot_filetab (int f, FILE * fp, char *tname)
{
   FILETABLETYPE * ft;
   assert ((f >= 0) && (f < FTABSIZE));
   ft = &filetab [f];
   assert (ft->fp == NULL);
   ft = &filetab[f];
   assert (ft->fp == NULL);
   ft->fp = fp;

   if ((ft->tname = malloc(strlen(tname)+1)) == NULL) {
          xlfail("insufficient memory");
     }
     strcpy (ft->tname, tname);
}

FILE * getfp_filetab (FILEP f)
{
    assert ((f >= 0) && (f < FTABSIZE));
    return (filetab [f].fp);
}

char * gettname_filetab (FILEP f)
{
    assert ((f >= 0) && (f < FTABSIZE));
    return (filetab [f].tname);
}

FILE * freeslot_filetab (FILEP f)
{
    FILETABLETYPE * ft;
    FILE * fp;
   assert ((f >= 0) && (f < FTABSIZE));
#if 0
   /* Don't free stdin, stdout and stderr. */
   if (f <= 2) return (NULL);
#endif   
   assert (filetab [f].fp != NULL);
   ft = &filetab [f];
   /* Keep the initial names of stdin, stdout and stderr. */
   if ((f > 2) && (ft->tname != NULL)) {
       free (ft->tname);
       ft->tname = NULL;
       }
   fp = ft->fp;
   ft->fp = NULL;
   return (fp);
}

FILEP osopen(name, mode)
  const char *name, *mode;
{
    int i=getslot();
    char namebuf[FNAMEMAX+1];
    FILE *fp;
    
    if (!truename((char *)name, namebuf))
        strcpy(namebuf, name);  /* should not happen */

    if ((filetab[i].tname = (char *)malloc(strlen(namebuf)+1)) == NULL) {
        xlfail("insufficient memory");
    }
    
    
    if ((fp = fopen(name,mode)) == NULL) {
        free(filetab[i].tname);
        return CLOSED;
    }

    filetab[i].fp = fp;

    strcpy(filetab[i].tname, namebuf);

    return i;
}
    
void osclose(f)
  FILEP f;
{
    if (filetab[f].fp != NULL)
        fclose(filetab[f].fp);
    /* remind stdin/stdout/stderr */
    if (f>2 && filetab[f].tname != NULL)
        free(filetab[f].tname);
    filetab[f].tname = NULL;
    filetab[f].fp = NULL;
}

size_t osread (void * buf, size_t size, size_t count, FILEP f)
{
   size_t rc;
   FILE * fp;
   fp = GETFP_FILETAB (f);
   rc = fread (buf, size, count, fp);
   return (rc); 
}

size_t osread_log (void * buf, size_t size, size_t count, 
   FILEP f, OSIOTYPE t, char * file, int line)
{
   size_t rc;
   FILE * fp;
   fp = GETFP_FILETAB (f);
   printf ("dbgread (%p, %zd, %zd, %d, %d)@%d file=%p\n", 
      buf, size, count, f, t, line, fp);
   printf ("- pos %lu\n", ftell (fp));
   rc = fread (buf, size, count, fp);
   if (rc != count) {
      printf ("- rc=%zd\n", rc);
      printf ("- err %d\n", ferror(fp));
   } else {
      switch (t)
      {
	 case OSIO_OFFTYPE:
	    assert (size == sizeof(OFFTYPE));
	    assert (count == 1);
	    printf ("- val offtype: " OFFFMT "\n", *((OFFTYPE *) buf));
	 break;
	 default:
	 break;
      }
   }
   return (rc); 
}

int osgetc (FILEP f)
{
   int rc;
   FILE * fp;
   fp = GETFP_FILETAB (f);
   rc = fgetc (fp);
   return (rc); 
}

int osgetc_log (FILEP f, OSIOTYPE t, char * file, int line)
{
   int rc;
   FILE * fp;
   fp = GETFP_FILETAB (f);
   printf ("dbggetc(%d,%d)@%d file=%p\n", f, t, line, fp);
   printf ("- pos %lu\n", ftell(fp));
   rc = fgetc (fp);
   printf ("- pos %lu\n", ftell(fp));
   printf ("- rc=%d\n", rc);
   return (rc); 
}

size_t oswrite (void * buf, size_t size, size_t count, FILEP f)
{
   size_t rc;
   FILE * fp;
   fp = GETFP_FILETAB (f);
   rc = fwrite (buf, size, count, fp);
   return (rc); 
}

size_t oswrite_log (void * buf, size_t size, size_t count, 
    FILEP f, OSIOTYPE t, char * file, int line)
{
   size_t rc;
   FILE * fp;
   fp = GETFP_FILETAB (f);
   printf ("dbgwrit (%p, %zd, %zd, %d, %d)@%d file=%p\n", buf, size, count, f, t, line, fp);
   printf ("- pos %lu\n", ftell (fp));
   switch (t)
   {
      case OSIO_OFFTYPE:
         assert (size == sizeof(OFFTYPE));
	 assert (count == 1);
         printf ("- val offtype: " OFFFMT "\n", *((OFFTYPE *) buf));
      break;
      default:
      break;
   }
   rc = fwrite (buf, size, count, fp);
   printf ("- rc=%zd\n", rc);
   return (rc); 
}

int osputc (int c, FILEP f)
{
   int rc;
   FILE * fp;
   fp = GETFP_FILETAB (f);
   rc = fputc (c, fp);
   return (rc); 
}

int osputc_log (int c, FILEP f, OSIOTYPE t,
   char * file, int line)
{
   int rc;
   FILE * fp;
   fp = GETFP_FILETAB (f);
   printf ("dbgputc(%d, %d, %d)@%d\n", c, f, t, line);
   printf ("- pos %lu: %d\n", ftell (fp), c);
   rc = fputc (c, fp);
   printf ("- rc=%d\n", rc);
   return (rc); 
}

#endif


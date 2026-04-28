/* This is a program which lists files and their sizes to standard output.
   The files are identified by using opendir/readdir/closedir.  */

#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/types.h>

int main(int argc, char** argv) {
  struct stat buf;
  int exists;
  DIR* d;
  struct dirent* de;

  d = opendir(".");
  if (d == NULL) {
    fprintf(stderr, "Couldn't open \".\"\n");
    exit(1);
  }

  for (de = readdir(d); de != NULL; de = readdir(d)) {
    exists = stat(de->d_name, &buf);
    if (exists < 0) {
      fprintf(stderr, "%s not found\n", de->d_name);
    } else {
      printf(
          "%s %lld %lld %lld\n", de->d_name, buf.st_size, buf.st_ino, buf.st_uid
      );
    }
  }
  closedir(d);
  return 0;
}


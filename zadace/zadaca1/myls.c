#include <dirent.h>
#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <time.h>
#include <unistd.h>

void print_entry(const char*, struct stat*);
char format_type(int);

void myls(char* path) {
  if (!path || strlen(path) == 0) {
    path = ".";
  }

  DIR* dir = opendir(path);

  struct stat fileStat;

  if (!dir) {
    print_entry(path, &fileStat);
    return;
  }

  struct dirent* de = readdir(dir);
  char fullpath[200];

  for (; de; de = readdir(dir)) {
    int curr_dir = strcmp(path, ".") == 0;
    if (!curr_dir)
      sprintf(fullpath, "%s/%s", path, de->d_name);

    print_entry(curr_dir ? de->d_name : fullpath, &fileStat);
  }

  closedir(dir);
}

void print_entry(const char* path, struct stat* fs) {
  int res = stat(path, fs);
  if (res < 0) {
    perror("Failed to read file stat!");
    return;
  }

  char type = format_type(fs->st_mode);

  struct tm* timestamp = localtime(&fs->st_atim.tv_sec);

  printf(
      "%ld %c %ld %d %d %ld ",
      fs->st_ino,
      type,
      fs->st_nlink,
      fs->st_uid,
      fs->st_gid,
      fs->st_size
  );

  printf(
      "%02d-%02d-%02d %02d:%02d ",
      timestamp->tm_year + 1900,
      timestamp->tm_mon + 1,
      timestamp->tm_mday,
      timestamp->tm_hour,
      timestamp->tm_min
  );

  printf("%s%c\n", path, type == 'd' ? '/' : ' ');
}

char format_type(int mode) {
  if (mode & S_IFDIR) {
    return 'd';
  }
  if (mode & S_IFREG) {
    return '-';
  }
  if (mode & S_IFBLK) {
    return 'b';
  }
  if (mode & S_IFCHR) {
    return 'c';
  }
  if (mode & S_IFLNK) {
    return 'l';
  }
  return ' ';
}

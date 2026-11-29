// Standart C style file io subsystem 
// and System timer (Tick )
// 2026/10   by kameya

#include <sys/param.h>
#include <time.h>
#include "fileio.h"

static char		curpath[MAX_PATH+32] = "";
static char*	curfilep = curpath;


//    ++++  一括ファイル操作系  ++++

// File-Load/Save/Free
void *
File_Load(char* filename,size_t* size) // 一気読込み
{
	FILE *fp;

	fp = fopen(filename, "rb");
	if (fp == NULL)
		return NULL;

    fseek(fp, 0, SEEK_END);
    int64_t fsize = ftell(fp);
    fseek(fp, 0, SEEK_SET);

	char *buffer = (char *)malloc((size_t)fsize);

	fsize = fread( buffer , sizeof(char) , (size_t)fsize , fp );
	fclose( fp );

	if (fsize <= 0){
		free(buffer);
		return NULL;
	}

	*size = fsize;

	return(buffer);
}

BOOL
File_Save(char* filename,void* dp, size_t size)//一気書込み
{
	FILE *fp;

	fp = fopen(filename, "wb");
	if (fp == NULL)
		return FALSE;

	uint32_t fsize = (uint32_t)fwrite( dp, 1,size, fp);

	fclose( fp );

   return(TRUE);
}

void
File_Free(void* fp)//一気解放
{
   free(fp);  
}

//    ++++  File-Open/Seek/Read/Write/Close  ++++
FILEH
File_Open(char* filename)//とりあえずOpen
{
	FILEH	ret;

	ret = fopen(filename , "rb");
	if(ret == NULL) return FALSE;

	return ret;
}

int16_t
File_Close(FILEH fp)//とりあえずClose
{
	if(fp != NULL){
	 fclose(fp);
	 fp = NULL;
	}

	return 0;
}

FILEH
File_Create(char* filename, int32_t ftype)//とりあえず作成
{
	FILEH	ret;

	(void)ftype;

	ret = fopen(filename , "rwb+");
	if(ret == NULL) return FALSE;

	return ret;
}

int64_t
File_Seek(FILEH fp, int64_t pointer, uint16_t mode)//とりあえずSeek
{
	uint32_t wmethod;
	switch (mode)
	{
	case FSEEK_SET://先頭
		wmethod = SEEK_SET;
		break;
	case FSEEK_CUR://現在
		wmethod = SEEK_CUR; 
		break;
	case FSEEK_END: //最後
		wmethod = SEEK_END; 
		break;
	default:
		return -1;
	}

	if(0 == fseek(fp, pointer, wmethod)){//Seek正常＝0
	 return ftell(fp);
	}

	return -1;
}

size_t
File_Read(FILEH fp, void *data, uint32_t length)//とりあえず読込
{

	return(fread(data, 1, length, fp));
}

size_t
File_Write(FILEH fp, void *data, uint32_t length)//とりあえず書込
{

	if (fwrite(data, 1, length, fp) != length){
		return 0;
	}

	return length;
}

//    ++++  カレントファイル操作系  ++++

// (curfilep add BaseURL)
void
File_Setcd(char* exename)
{

	strncpy(curpath, exename, sizeof(curpath));

	int32_t pos = (int32_t)strlen(curpath);

	if (pos) {//文字数0じゃない？
		if (curpath[pos-1] == '/'){
		  pos--;
		}
		if ((pos + 2) >= sizeof(curpath)) return;//BufferOverflowチェック
	}

	curpath[pos] = '/';
	pos++;

	curfilep = curpath + pos;
	*curfilep = '\0';

	return;
}

//    ++++  URL操作系  ++++
char*
File_Getcd(char* filename)
{

	strncpy(curfilep, filename, MAX_PATH - (curfilep - curpath));
	return curpath;
}

FILEH
File_OpenCurDir(char* filename)
{

	strncpy(curfilep, filename, MAX_PATH - (curfilep - curpath));
	return File_Open(curpath);
}

FILEH
File_CreateCurDir(char* filename, int32_t ftype)
{

	strncpy(curfilep, filename, MAX_PATH - (curfilep - curpath));
	return File_Create(curpath, ftype);
}

/*    ++++  for Kernel Time(SystemTick)  ++++*/
/* 1ns/unit */
uint64_t
Get_nsecCount(void)
{
#define	NSEC_PER_SEC	1000000000

  struct timespec ts;

  clock_gettime(CLOCK_MONOTONIC, &ts);
  uint64_t boottime_nsec = (ts.tv_sec * NSEC_PER_SEC) + (ts.tv_nsec);
  return(uint64_t)boottime_nsec;
}

/* ms/unit（49日周期の場合もある） */
uint64_t
Get_msecCount(void)
{
#define	MSEC_PER_SEC	1000
#define	NSEC_PER_MSEC	1000000

  struct timespec ts;

  clock_gettime(CLOCK_MONOTONIC, &ts);
  uint64_t boottime_msec = (ts.tv_sec * MSEC_PER_SEC) + (ts.tv_nsec / NSEC_PER_MSEC);
  return(uint64_t)boottime_msec;
}


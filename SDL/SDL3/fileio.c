// New SDL3 base file io subsystem.
// and System timer (Tick )
// 2026/10   by kameya

#include <time.h>
#include "fileio.h"

static char		curpath[MAX_PATH+32] = "";
static char*	curfilep = curpath;


//    ++++  一括ファイル操作系(SDL3)  ++++

// File-Load/Save/Free
void *
File_Load(char* filename,size_t* size) // 一気読込み
{
   return(SDL_LoadFile(filename, size));
}

BOOL
File_Save(char* filename,void* dp, size_t size)//一気書込み
{
   return(SDL_SaveFile(filename, dp, size));
}

void
File_Free(void* fp)//一気解放
{
   SDL_free(fp);
}

//    ++++  File-Open/Seek/Read/Write/Close(SDL3)  ++++
FILEH
File_Open(char* filename)//とりあえずOpen
{
	SDL_IOStream	*ret;
	ret = NULL;

	ret = SDL_IOFromFile(filename, "r+b");
	if (ret != NULL) {
		return ret;
	}

	ret = SDL_IOFromFile(filename, "rb");
	if (ret != NULL) {
		return ret;
	}

	return ret;
}

int16_t
File_Close(FILEH fp)//とりあえずClose
{
	if (fp != NULL) {
		SDL_CloseIO((SDL_IOStream*)fp);
		fp = NULL;
	}

	return 0;
}

FILEH
File_Create(char* filename, int32_t ftype)//とりあえず作成
{
	SDL_IOStream	*ret;
	ret = NULL;

	ret = SDL_IOFromFile(filename, "wb");
	if (ret != NULL) {
		return ret;
	}

	ret = SDL_IOFromFile(filename, "w+b");
	if (ret != NULL) {
		return ret;
	}

	return ret;
}

int64_t
File_Seek(FILEH fp, int64_t pointer, uint16_t mode)//とりあえずSeek
{
	int64_t s;

	switch(mode)
	{
	case FSEEK_SET:
		s = SDL_SeekIO((SDL_IOStream*)fp,pointer, SDL_IO_SEEK_SET);
		break;
	case FSEEK_CUR:
		s = SDL_SeekIO((SDL_IOStream*)fp,pointer, SDL_IO_SEEK_CUR);
		break;
	case FSEEK_END:
		s = SDL_SeekIO((SDL_IOStream*)fp,pointer, SDL_IO_SEEK_END);
		break;
	}

	return s;
}

size_t
File_Read(FILEH fp, void *data, uint32_t length)//とりあえず読込
{
	size_t	s;

	s = SDL_ReadIO((SDL_IOStream*)fp, data, length);
	if(s != length){
		//SDL_assert(false);
		return 0;
	}

	return s;
}

size_t
File_Write(FILEH fp, void *data, uint32_t length)//とりあえず書込
{
	size_t	s;

	s = SDL_WriteIO((SDL_IOStream*)fp, data, length);
	if (s != length) {
		//SDL_assert(false);
		return 0;
	}

	return s;
}

//    ++++  カレントファイル操作系  ++++

// curfilep にBaseURLの最終ポインタを設定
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

/*    ++++  for Kernel Time(SDL3)  ++++*/
/* 1ns/unit */
uint64_t
Get_nsecCount(void)
{
  return(uint64_t)SDL_GetTicksNS();
}

/* ms/unit（49日周期の場合もある） */
uint64_t
Get_msecCount(void)
{
  return(uint64_t)SDL_GetTicks();
}


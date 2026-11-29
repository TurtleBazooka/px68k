#include "common.h"
//#include "SDL2/SDL.h"

#define		FILEH		void *

enum {
	FTYPE_NONE = 0,		// 自動判別 or PC
	FTYPE_SMIL,			// システム予約
	FTYPE_TEXT,			// テキストファイル
	FTYPE_BMP,			// Bitmap
	FTYPE_PICT,			// Picture (予約)
	FTYPE_PNG,			// Png (予約)
	FTYPE_WAV,			// Wave
	FTYPE_D88,			// D88
	FTYPE_BETA,			// ベタイメージ
	FTYPE_THD,			// .thd ハードディスクイメージ
	FTYPE_HDI,			// .hdi ハードディスクイメージ
	FTYPE_HDD,			// .hdd ハードディスクイメージ (予約)
	FTYPE_S98,			// .s98 ハードディスクイメージ
	FTYPE_MIMPI,			// mimpi defaultファイル
	FTYPE_SRAM			// SRAM
};

#define		FSEEK_SET	0
#define		FSEEK_CUR	1
#define		FSEEK_END	2

#ifdef __cplusplus
extern "C" {
#endif
							// DOSIO:関数の準備
void dosio_init(void);
void dosio_term(void);
							// ファイル一括操作
void *File_Load(char* filename,size_t* size);
BOOL  File_Save(char* filename,void* dp, size_t size);
void  File_Free(void* fp);
							// ファイル操作
FILEH File_Open(char* filename);
int16_t  File_Close(FILEH handle);
FILEH File_Create(char* filename, int32_t ftype);
int64_t File_Seek(FILEH handle, int64_t pointer, uint16_t mode);
size_t File_Read(FILEH handle, void *data, uint32_t length);
size_t File_Write(FILEH handle, void *data, uint32_t length);

							// カレントファイル操作
void File_Setcd(char* exename);
char* File_Getcd(char* filename);
FILEH File_OpenCurDir(char* filename);
FILEH File_CreateCurDir(char* filename, int32_t ftype);

							// for System ticks
uint64_t Get_nsecCount(void);
uint64_t Get_msecCount(void);

#ifdef __cplusplus
};
#endif

#ifndef _mybmp_h__
#define _mybmp_h__
//-------------------------------------------------------------------

#ifdef __cplusplus
extern "C" {
#endif

#ifdef WIN32
#	define ROOT_PATH "./jni"
#else
#	define ROOT_PATH "/mnt/sdcard"
#	define stricmp strcasecmp
#endif

enum {
	eRGB_MIN = 0,
	eRGB_565,
	eRGB_888,
	eRGBX_8888,

	eRGB_AUTO,
	eRGB_MAX
};

#define UpAlign4(n) (((n) + 3) & ~3)
#define UpAlign8(n) (((n) + 7) & ~7)

#define BMP_HEAD_SIZE 14

static const char * g_rgbstr[] =
{
	"",
	"rgb565",
	"rgb888",
	"rgbx8888",
};

static const int g_rgbbpp[] = 
{
	0, 16, 24, 32,
};

enum {
	eACTION_MIN = -1,
	eBMP_RGB565_TO_FB0_RGB565,
	eBMP_RGB565_TO_FB0_RGB888,
	eBMP_RGB888_TO_FB0_RGB565,
	eBMP_RGB888_TO_FB0_RGB888,

	eACTION_MAX,

	eBMP_TO_BMP,//WIN32�²�����
};

typedef struct bmp_header
{
	short twobyte			;//�����ֽڣ�������֤�����Ա�������У��������ַ���д���ļ���
	//14B
	char bfType[2]			;//!�ļ�������,��ֵ������0x4D42��Ҳ�����ַ�'BM'
	unsigned int bfSize		;//!˵���ļ��Ĵ�С�����ֽ�Ϊ��λ
	unsigned int bfReserved1;//��������������Ϊ0
	unsigned int bfOffBits	;//!˵�����ļ�ͷ��ʼ��ʵ�ʵ�ͼ�����֮����ֽڵ�ƫ����������Ϊ14B+sizeof(BMPINFO)
}BMPHEADER;

typedef struct //tagBMPINFO
{
	//40B
	unsigned int biSize			;
	int biWidth					;
	int biHeight				;
	unsigned short biPlanes		;
	unsigned short biBitCount	;
	unsigned int biCompression	;
#define BI_RGB        0L
#define BI_RLE8       1L
#define BI_RLE4       2L
#define BI_BITFIELDS  3L
	unsigned int biSizeImage	;
	int biXPelsPerMeter			;
	int biYPelsPerMeter			;
	unsigned int biClrUsed		;
	unsigned int biClrImportant	;
}BMPINFO;

typedef struct
{
	BMPINFO i;
}RGB888INFO;

typedef struct
{
	BMPINFO i;
	unsigned int rgb[4];
}RGB565INFO;

typedef struct
{
	BMPINFO i;
	unsigned int rgb[4];
}RGBX8888INFO;

int save_bmp(const char * path, int w, int h, void * pdata, int bpp);
int screen_shot(const char * path);
int shot(int argc, char * argv[]);

struct tagBMP_Read;
typedef struct tagBMP_Read BMP_READ;

BMP_READ * bmp_open(const char * path);
void bmp_close(BMP_READ * bmp);
int bmp_width(BMP_READ * bmp);
int bmp_height(BMP_READ * bmp);
int bmp_bpp(BMP_READ * bmp);
void * bmp_data(BMP_READ * bmp);
int bmp_forward(BMP_READ * bmp);

typedef struct tagImageInfo {
	int bpp;
	int width;
	int height;
}ImageInfo;
int bmp_info(const char * path, ImageInfo * imageinfo);

void rgb_copy(const void * psrc, void * pdst, int sw, int sh, int dw, int dh, int bpp);
void rbg565_copy(const void * psrc, void * pdst, int sw, int sh, int dw, int dh);
void rbg888_copy(const void * psrc, void * pdst, int sw, int sh, int dw, int dh);
void rbgx8888_copy(const void * psrc, void * pdst, int sw, int sh, int dw, int dh);

void line_reversal(void * pdata, int w, int h, int bpp);
void rgb565_line_reversal(void * p565, int w, int h);
void rgb888_line_reversal(void * p888, int w, int h);
void rgbx8888_line_reversal(void * p8888, int w, int h);

typedef void * (* RGB_CONVERT_FUN)(const void * psrc, int w, int h);
void * rgb565_to_rgb888_buffer(const void * psrc, int w, int h);
void * rgb888_to_rgb565_buffer(const void * psrc, int w, int h);
void * rgb565_to_rgbx8888_buffer(const void * psrc, int w, int h);
void * rgbx8888_to_rgb565_buffer(const void * psrc, int w, int h);
void * rgb888_to_rgbx8888_buffer(const void * psrc, int w, int h);
void * rgbx8888_to_rgb888_buffer(const void * psrc, int w, int h);
RGB_CONVERT_FUN get_convert_func(int frombpp, int tobpp);


int bmp_to_screen(const char * path);

int tofb(char *path_p);
int ScreenShotRegion(const char * path,int x_min,int y_min,int x_max,int ymax);


#ifdef __cplusplus
};
#endif

//-------------------------------------------------------------------
#endif // #ifndef _mybmp_h__






















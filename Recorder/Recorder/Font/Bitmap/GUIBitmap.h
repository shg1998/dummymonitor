#ifndef __GUI_BITMAP_H_
#define __GUI_BITMAP_H_

//#include "RTL.h"
#include "PortGUI.h"

#define GUI_BITMAP_TRANSPARENT  0x8  /*(1<<3)*/
#define GUI_BITMAP_REVERSE      0x10 /*(1<<4)*/
#define GUI_BITMAP_ROTATION     0x40 /*(1<<6)*/

typedef struct
{
    GUI_CONST U8 GUI_PTR *pData;
    U8 MapWidth;             /* Exm: character width    */
    U8 Width;                /* Exm: character xadvance */
    U8 MapHeight;            /* Exm: character hight    */
    U8 Height;               /* Exm: Font hight         */
    U8 nBpp;
    F32 XScale;
    F32 YScale;
    S16 Xoffset;
    S16 Yoffset;
}GUI_Bitmap;

/************************
* Monochrome Bitmap Color
*/
typedef struct 
{
    GUI_TYPE_COLOR FgColor;
    GUI_TYPE_COLOR BgColor;
}MpixelColor;


class Bitmap
{
public:
    Bitmap(void);
    ~Bitmap(void);
    U8 IsRotation(void);
    U8 IsReverse(void);
    U8 IsTransparent(void);
    void SetProperty(U8 bitNum);
    void ClearProperty(U8 bitNum);

private:

protected:
    void Write(GUI_Bitmap *pBmap, GUI_Point *p, MpixelColor *pMBmapColr);
    U8 Status;
};




#endif


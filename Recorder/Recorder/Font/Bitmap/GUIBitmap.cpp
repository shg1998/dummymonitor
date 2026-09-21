#include "GUIBitmap.h"
#include "AA.h"
//#include "LCDColor.h"
//#include "LCDApi.h"

/*
 mask: means section of byte According to bpp.
 Exm: byte = 0x69 or ob01101001, bpp=2, mask=2
 (0x69 >> 4)& (0x3) = 0b10
*/
#define FONT_INTENSITY_AA(byte, mask, bpp)  ((byte>>(mask * bpp)) & ((1<<bpp)-1))
#define BIT_IS_SET(var, bit)                ((var) & (1<<(bit))) 
#define BIT_IS_CLEAR(var, bit)              (!((var) & (1<<(bit)))) 

//????????????????????
#define XY_COORDIN_OUT_BREAK(_x, _y)  \
if (((_x < GUI_ClipRect.x0) || (_x > GUI_ClipRect.x1)) &&     \
   ((_y < GUI_ClipRect.y0) || (_y > GUI_ClipRect.y1))) break; \

extern void LCDApi_PutPixel(LCD_TYPE_X x, LCD_TYPE_Y y, GUI_TYPE_COLOR Color);
extern GUI_TYPE_COLOR LCDApi_GetPixel(LCD_TYPE_X x, LCD_TYPE_Y y);
#define UiBitMap_GetPoint LCDApi_GetPixel//LCDApi_GetPixel //LCDApi.LCDDev.pfGetPixel
#define UiBitMap_SetPoint LCDApi_PutPixel //LCDApi.LCDDev.pfPutPixel

/*************************************************************************
* Constructor metod.
*************************************************************************/
Bitmap::~Bitmap()
{

}

/*************************************************************************
*
*************************************************************************/
Bitmap::Bitmap()
{
    Status = 0;
}

/*************************************************************************
* Is rotation?
*************************************************************************/
U8 Bitmap::IsRotation(void)
{
    return ((Status & GUI_BITMAP_ROTATION) ? __TRUE_ : __FALSE_);
}

/*************************************************************************
* Is reverse?
*************************************************************************/
U8 Bitmap::IsReverse(void)
{
    return ((Status & GUI_BITMAP_REVERSE) ? __TRUE_ : __FALSE_);
}

/*************************************************************************
* Set status bit
*************************************************************************/
void Bitmap::SetProperty(U8 bitNum)
{
    Status |= (bitNum);
}

/*************************************************************************
* Clear status bit
*************************************************************************/
void Bitmap::ClearProperty(U8 bitNum)
{
    Status &= (~bitNum);
}

/*************************************************************************
* Is bitmap transparent?
*************************************************************************/
U8 Bitmap::IsTransparent()
{
    return ((Status & GUI_BITMAP_TRANSPARENT) ? __TRUE_ : __FALSE_);
}

/*************************************************************************
* Put char monochorom.
* pBmap->nBpp == NumBitPerPixl
*
* tmpByte<15 => baraye inke agar tmpByte==15 bod bayad range font tamaman
* be jaye pixel gharar girad pas niyazi be khandane pixel zirin m mohasebat
* digar nist. 
* 0 != AA => agar temp byte sefr bashad hich pixeli nabayad neveshteh shavad
* v ya bayad range backgerund(NonTransparence) neveshteh shavad pas baz niyazi
* be khandane pixxele zirin nadarim.
*
* ColrMBmap: Color of monochrome bitmap.
*************************************************************************/
void Bitmap::Write(GUI_Bitmap *pBmap, GUI_Point *p, MpixelColor *pMBmapColr)
{
    U8 	byte 	= 0;
    U8 	maske = 0;
    U32 xPos=0,
        yPos=0;
    S16 xc = 0,
        yc = 0;
    U8  sx =0;
    U8  sy =0;
    U8  BytesPerLine = 0;
    U8  Rot = IsRotation();
    U8  Transparent = IsTransparent();
    U8 numPixlInByte = 0;

    S8 Tmp = pBmap->Width - (pBmap->MapWidth+pBmap->Xoffset);
    U8 t=0;

    if((__NULL_ == p) || (__NULL_ == pBmap))
    {
        return;
    }

    if(pBmap->MapWidth > pBmap->Width)
    {
        pBmap->Width = pBmap->MapWidth;
    }

    numPixlInByte = (8/pBmap->nBpp);
    if((pBmap->MapWidth % numPixlInByte) == 0)
    {
        BytesPerLine	 = (U8(pBmap->MapWidth/numPixlInByte));
    }
    else
    {
        BytesPerLine	 = (U8(pBmap->MapWidth/numPixlInByte)) + 1;
    }

    for(yc = 0; yc < pBmap->Height; yc++)
    {
        maske = BytesPerLine*8  - pBmap->MapWidth*pBmap->nBpp;
        maske /= pBmap->nBpp;                                                /* 4: means any pixel is 4 bit */
        if(GUI_BITMAP_REVERSE == (Status & GUI_BITMAP_REVERSE))
        {
            yPos = (((U16)pBmap->Height-yc)*pBmap->YScale + p->y);
        }
        else
        {
            yPos = (((U16)yc)*pBmap->YScale + p->y);
        }
        //Y_COORDIN_OUT_CONTINUE(yPos);

        xc = pBmap->Width-1;
        if(Tmp<0 && pBmap->Xoffset>0)
            xc = pBmap->Width-1- Tmp;
        //if(pBmap->Xoffset<0)
        //	 xc = pBmap->Width-1+ pBmap->Xoffset;
        for(t=pBmap->MapWidth-1; xc >=0; xc--)
        {
            if(maske > (numPixlInByte-1))                                       /* any byte contain n pixel. */
            {
                maske = 0;
            }

            U8 AA = 0;
            GUI_TYPE_COLOR PixelColor =0;
            xPos = (U32)xc*pBmap->XScale + p->x;
            XY_COORDIN_OUT_BREAK(xPos, yPos);

            if((yc < pBmap->Yoffset)  || (yc >=(pBmap->MapHeight+pBmap->Yoffset)))
            {
                AA = 0;
                PixelColor = pMBmapColr->BgColor;
                byte=0;
            }
            else
            {
                S16 a = (pBmap->Xoffset>0 ? pBmap->MapWidth+pBmap->Xoffset: pBmap->MapWidth);
                if((S8)t<0 || (xc >=(a /*pBmap->MapWidth+pBmap->Xoffset*/)))
                {
                    AA = 0;
                    PixelColor = pMBmapColr->BgColor;
                    byte=0;
                }
                else{
                    byte = pBmap->pData[t--/numPixlInByte];
                    if(1 == pBmap->nBpp)
                    {
                        AA = BIT_IS_SET(byte, /*maske*/maske++);
                        if(AA)
                        {
                            PixelColor = pMBmapColr->FgColor;
                        }
                        else
                        {
                            PixelColor = pMBmapColr->BgColor;
                        }
                    }
                    else if(pBmap->nBpp > 1)
                    {
                        AA = FONT_INTENSITY_AA(byte, /*maske*/maske++, pBmap->nBpp);
                        if(AA == ((1<<pBmap->nBpp)-1))
                        {
                            PixelColor = pMBmapColr->FgColor;
                        }
                        else if(0 == AA)
                        {
                            PixelColor = pMBmapColr->BgColor;
                        }
                        else if((0 != AA))
                        {
                            if(__TRUE_ == Rot)
                            {
                                if(__TRUE_ == Transparent)
                                {
                                    PixelColor = UiBitMap_GetPoint(yPos +sy,xPos+sx);
                                }
                                else
                                {
                                    PixelColor = pMBmapColr->BgColor;
                                }
                            }
                            else
                            {
                                if(__TRUE_ == Transparent)
                                {
                                    PixelColor = UiBitMap_GetPoint(xPos +sx,yPos+sy);
                                }
                                else
                                {
                                    PixelColor = pMBmapColr->BgColor;
                                }
                            }
                            PixelColor = AA4Pixel(PixelColor, pMBmapColr->FgColor, AA);
                        }
                    }
                }
            }

            for(sx = 0; sx < pBmap->XScale; sx++)
            {
                for(sy = 0; sy < pBmap->YScale; sy++)
                {
                    if(__TRUE_ == Rot)
                    {
                        if(__NULL_ != pMBmapColr)
                        {
                            if((AA) || (__FALSE_ == Transparent))
                            {
                                UiBitMap_SetPoint(yPos +sy, xPos+sx, PixelColor);
                            }
                        }
                        else
                        {
                            /* reserv for color bitmap */
                        }
                    }
                    else
                    {
                        if(__NULL_ != pMBmapColr)
                        {
                            if((AA) || (__FALSE_ == Transparent))
                            {
                                UiBitMap_SetPoint(xPos +sx, yPos+sy, PixelColor);
                            }
                        }
                        else
                        {
                            /* reserv for color bitmap */
                        }
                    }
                }/* for sy */
            }/* for sx */
            //					if(((xc >= (pBmap->Xoffset))) && (xc <(pBmap->MapWidth+pBmap->Xoffset)))
            //						{
            //						 maske++;
            //					 }
        }/* for xc	*/
        if((yc >= pBmap->Yoffset) && (yc < (pBmap->MapHeight+pBmap->Yoffset)))     /* for variable birmap heght(Exm: VH font). */
        {
            pBmap->pData += BytesPerLine;
        }
    }/* for yc */

}


//**********************************************************
#define	DOTLINEBUFF_LEN	216
unsigned char DOT_LINE_BUFF[DOTLINEBUFF_LEN];
unsigned short HeaderTxt_Buff[50 * 50] = { 0 };
void update_text_dot_line(unsigned char Data, unsigned int Position)
{
    unsigned char Data_L, Data_H;
    unsigned int Data_int, Pos_H, Pos_L;
    Pos_H = Position / 8;
    Pos_L = Position % 8;
    Data_int = (int)Data;
    Data_int = Data_int << Pos_L;
    Data_L = (char)Data_int;
    Data_H = (char)(Data_int >> 8);
    DOT_LINE_BUFF[Pos_H] = DOT_LINE_BUFF[Pos_H] | Data_L;
    DOT_LINE_BUFF[Pos_H + 1] = DOT_LINE_BUFF[Pos_H + 1] | Data_H;
}
void electro()
{


}

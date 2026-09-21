#include "PortGUI.h"
#include "PublicFont.h"

U8 RecBitMapBuff[REC_MAX_NUM_LINE][REC_MAX_NUM_COL];
U8 sendRecBitMapBuff[REC_MAX_NUM_LINE][REC_MAX_NUM_COL*FONT_BUFF_SCALE];


#define Y_COORDIN_OUT_RETURN(_y)    \
if ((_y < GUI_ClipRect.y0) ||     \
    (_y > GUI_ClipRect.y1)) return;

#define Y_COORDIN_OUT_CONTINUE(_y)  \
if ((_y < GUI_ClipRect.y0) ||     \
    (_y > GUI_ClipRect.y1)) continue;

#define X_COORDIN_OUT_RETURN(_x)    \
if ((_x < GUI_ClipRect.x0) ||     \
    (_x > GUI_ClipRect.x1)) return;

#define X_COORDIN_OUT_CONTINUE(_x)  \
if ((_x < GUI_ClipRect.x0) ||     \
    (_x > GUI_ClipRect.x1)) continue;

#define X_COORDIN_OUT_CLIP(_x)      /*x never time lower than zero.*/ \
if(_x > (GUI_LCD_LENGTH-1)){_x = GUI_LCD_LENGTH -1;}

#define Y_COORDIN_OUT_CLIP(_y)      /*y never time lower than zero.*/ \
if(_y > (GUI_LCD_HEIGHT-1)){_y = GUI_LCD_HEIGHT -1;}


/*******************************************************************//*!**
 *  @berif :  function.
 *  @Note  :
*************************************************************************/
void testBitmapBuff()
{
    for (int i=0; i<REC_MAX_NUM_LINE;i++)
    {
        int x = REC_MAX_NUM_LINE-i;
        for (int j=0;j<REC_MAX_NUM_COL; j++)
        {
            if(x == 0x1b) x = 0x1a;
            RecBitMapBuff[i][j] = x;
        }
    }
}

/*******************************************************************//*!**
 *  @berif :  function.
 *  @Note  :
 *
 *  @param : void
 *  @return: None
 *
*************************************************************************/
#include <iostream>
/*U8 putMeminFile1()
{
    U8 tmp[REC_MAX_NUM_LINE][REC_MAX_NUM_COL]={0};
    FILE *OutFile;
    if (NULL == (OutFile = fopen("recorder.txt", "w")))
    {
        return 0;
    }

    for (int i=0; i<REC_MAX_NUM_LINE;i++)
    {
        int k =0;
        L1:
        for (int j=0;j<REC_MAX_NUM_COL; j++)
        {
            U8 byte = RecBitMapBuff[i][j];
            tmp[i][j] = RecBitMapBuff[i][j];
            U8 b = byte & (1 << k);
            if(b) fprintf(OutFile, "@");
            else fprintf(OutFile, "-");
        }
        fprintf(OutFile, "\r");
        if(++k<8) goto L1;
    }

    fclose(OutFile);
}*/
void scaleBuff()
{
    for (int i=0; i<REC_MAX_NUM_LINE;i++)
    {
        for (int j=0;j<REC_MAX_NUM_COL; j++)
        {
            U8 byte = RecBitMapBuff[i][j];
            for(int k=0; k<FONT_BUFF_SCALE; k++)
            {
                sendRecBitMapBuff[i][j*FONT_BUFF_SCALE+k] = byte;
            }
        }
    }
}

void clearFontBuff()
{
    //int numByte = 8/scaleBuff;  /* 8 is num of bit in byte */

    for (int i=0; i<REC_MAX_NUM_LINE;i++)
    {
        for (int j=0;j<REC_MAX_NUM_COL; j++)
        {
            RecBitMapBuff[i][j] = 0x0;
        }
    }
}

U8 putMeminFile2()
{
    FILE *OutFile;

    scaleBuff();
    if (NULL == (OutFile = fopen("recorder.txt", "w")))
    {
        return 0;
    }

    for (int i=0; i<REC_MAX_NUM_LINE;i++)
    {
        int k =7;
        L1:
        for (int j=0;j<REC_MAX_NUM_COL; j++)
        {
            U8 byte = sendRecBitMapBuff[i][j];
            U8 b = byte & (1 << k);
            if(b) fprintf(OutFile, "@");
            else fprintf(OutFile, "-");
        }
        fprintf(OutFile, "\r");
        if(--k>=0) goto L1;
    }

    fclose(OutFile);
}
/*******************************************************************//*!**
 *  @berif :  function.
 *  @Note  :
 *
 *  @param : void
 *  @return: None
 *
*************************************************************************/
U8 putMeminFileHex()
{
    FILE *OutFile;
    if (NULL == (OutFile = fopen("recorderHex.txt", "w")))
    {
        return 0;
    }

    fprintf(OutFile, "const unsigned char BMP_sample[%d][216]={\n",REC_MAX_NUM_COL);
    for (int i=0; i<REC_MAX_NUM_COL;i++)
    {
        //for (int j=0;j<REC_MAX_NUM_LINE;j++)
        for (int j=REC_MAX_NUM_LINE-1;j>=0;j--)
        {
            U8 byte = sendRecBitMapBuff[j][i];
            fprintf(OutFile, "0x%x,",byte);
        }
        fprintf(OutFile, "\r");
    }
    fprintf(OutFile, "};");
    fclose(OutFile);
}

/*void putPixelInMem1(LCD_TYPE_X x, LCD_TYPE_Y y, GUI_BOOL pixel)
{
    //U16 xBit = x % 8,
    //U16 xByte = x ;/// 8;
    U16 yBit = y % 8,
        yByte = y / 8;
    U8 b = 0;

    b = RecBitMapBuff[yByte][x];
    if(pixel)
        b |= pixel<< yBit;
    else
        b &= ~(pixel << yBit);

    RecBitMapBuff[yByte][x] = b;

    //REC_MAX_NUM_LINE][REC_MAX_NUM_COL
}*/

void putPixelInMem2(LCD_TYPE_X x, LCD_TYPE_Y y, GUI_BOOL pixel)
{
    //U16 xBit = x % 8,
    //U16 xByte = x ;/// 8;

    //U8 RecBitMapBuff[REC_MAX_NUM_LINE][REC_MAX_NUM_COL];
    if(x>REC_MAX_NUM_COL || y>REC_MAX_NUM_LINE*8) return;

    U32 yBit = 7-(y % 8),
        yByte = y / 8;
    U8 b = 0;

    b = RecBitMapBuff[yByte][x];
    if(pixel)
        b |= pixel<< yBit;
    else
        b &= ~(pixel << yBit);

    if(0x1b == b) b=0x1a;
    RecBitMapBuff[yByte][x] = b;

    //REC_MAX_NUM_LINE][REC_MAX_NUM_COL
}

/*******************************************************************//*!**
 *  @berif :  function.
 *  @Note  :
 *
 *  @param : void
 *  @return: None
 *
*************************************************************************/
void LCDApi_PutPixel(LCD_TYPE_X x, LCD_TYPE_Y y, GUI_TYPE_COLOR Color)
{
    static U32 cnt=0;
    //?????????????????????
    X_COORDIN_OUT_RETURN(x);
    Y_COORDIN_OUT_RETURN(y);
    X_COORDIN_OUT_CLIP(x);
    Y_COORDIN_OUT_CLIP(y);

    //if((cnt++ %2)==1) return;
    //putPixelInMem1(x, y, (Color==BLACK24 ? 1 : 0));
    putPixelInMem2(x, y/2, (Color==BLACK24 ? 1 : 0));

}

GUI_TYPE_COLOR LCDApi_GetPixel(LCD_TYPE_X x, LCD_TYPE_Y y)
{
    return BLACK24;
}
///////////////////////////TESTTTTTTTTTTTTT/////////////////

void LCD_DrawLine1(GUI_TYPE_X x1, GUI_TYPE_Y y1, GUI_TYPE_X x2, GUI_TYPE_Y y2, GUI_TYPE_COLOR color)
{
    U16 t;
    int xerr=0,yerr=0,delta_x,delta_y,distance;
    int incx,incy,uRow,uCol;

    delta_x=x2-x1; 											/*݆̣ظҪն		*/
    delta_y=y2-y1;
    uRow=x1;
    uCol=y1;
    if(delta_x>0)incx=1; 									/*ʨ׃եҽ׽в		*/
    else if(delta_x==0)incx=0;								/*ԹֱП 	  		*/
    else {incx=-1;delta_x=-delta_x;}
    if(delta_y>0)incy=1;
    else if(delta_y==0)incy=0;								/*ˮƽП 	  		*/
    else{incy=-1;delta_y=-delta_y;}
    if( delta_x>delta_y)distance=delta_x; 					/*ѡȡܹѾնظҪס*/
    else distance=delta_y;
    for(t=0;t<=distance+1;t++ )								/*ۭПˤԶ 			*/
    {
        LCDApi_PutPixel(uRow,uCol, color);							/*ۭ֣ 				*/
        xerr+=delta_x ;
        yerr+=delta_y ;
        if(xerr>distance)
        {
            xerr-=distance;
            uRow+=incx;
        }
        if(yerr>distance)
        {
            yerr-=distance;
            uCol+=incy;
        }
    }
}

void putVerLine(GUI_TYPE_X x, GUI_TYPE_Y y1, GUI_TYPE_Y y2, U16 space=1)
{
    for(int i=y1; i<y2; i+=space)
    {
        LCDApi_PutPixel(x, i, BLACK24);
    }
}

void putHorLine(GUI_TYPE_X x1, GUI_TYPE_Y x2, GUI_TYPE_Y y, U16 space=1)
{
    for(int i=x1; i<x2; i+=space)
    {
        LCDApi_PutPixel(i, y, BLACK24);
    }
}


void LCDApi_PutRect1(GUI_TYPE_X x0, GUI_TYPE_Y y0, GUI_TYPE_X x1, GUI_TYPE_Y y1, U8 Thickness, U16 space=1)
{
    U16 i=0;
    for(i=0; i<Thickness; i++)
    {
        putVerLine(x0+i, y0, y1, space);//LCD_DrawLine1(x0+i, y0, x0+i, y1, Color);              /* Left  */
        putVerLine(x1-i, y0, y1, space);//LCD_DrawLine1(x1-i, y0, x1-i, y1, Color);              /* Right */
        putHorLine(x0, x1, y0+i, space);//LCD_DrawLine1(x0, y0+i, x1, y0+i, Color);              /* Up    */
        putHorLine(x0, x1, y1-i, space);//LCD_DrawLine1(x0, y1-i, x1, y1-i, Color);              /* Down  */
    }
}

void grid(GUI_TYPE_X x, GUI_TYPE_Y y)
{
    LCDApi_PutRect1(x, y, x+50, y+40, 1, 2);
    for(int i=1; i<5; i++)
    {
        //putVerLine(x+i*10, y, y+40, 4);
        putHorLine(x, x+50, y+i*8 , 5);
    }

}
void grid(GUI_TYPE_X x, GUI_TYPE_Y y, U32 numX, U32 numY)
{
    for(int i=0; i<numX; i++)
    {
        for(int j=0; j<numY; j++){
            grid(x+i*50, y+j*40);
        }
    }

}
//////////////////////////////////////////////////////////////////////////////
/// \brief SetPointArc
/// \param x
/// \param y
/// \param color
/// \param distance1
/// \param distance2
//////////////////////////////////////////////////////////////////////////////


#include <math.h>
#define GUI_PI       3.14159265358979323846

//calc x in r2=x2+y2
static void _CalcX(int*px, int y, U32 r2) {
    int x = *px;
    U32 y2 = (U32)y*(U32)y;
    U32 r2y2 = r2 - y2;     //r2=x2+y2 => x2=r2-y2
    U32 x2;
    if (y2 >= r2) {
        *px = 0;
        return;
    }
    /* x2 = r2-y2 */
    do {
        x++;
        x2 = (U32)x*(U32)x;
    } while (x2 < r2y2);
    *px = x - 1;
}

static float _CalcInterSectLin(float y, float y0, float y1, float x0, float x1) {
    if (y1 == y0) {
        return y0;
    }
    else {
        float Slope = (x1 - x0) / (y1 - y0);
        return (y - y0)*Slope + x0;
    }
}

void SetPointArc(int x, int y, GUI_TYPE_COLOR color, float distance1, float distance2)
{
    //float distance;
    U8 red, green, blue;
    GUI_TYPE_COLOR bgColor;

    distance1 = 0;
    distance2 = 1;

    //bgColor = 0x0;//LCDApi_GetPixel(x, y);
    //red = (U8)(distance1*GetRValue(bgColor)) + (U8)(distance2*GetRValue(color));
    //green = (U8)(distance1*GetGValue(bgColor)) + (U8)(distance2*GetGValue(color));
    //blue = (U8)(distance1*GetBValue(bgColor)) + (U8)(distance2*GetBValue(color));
    //LCD_SetPoint(x,y, RGB(red, green, blue));
    LCDApi_PutPixel(x,y, BLACK24);
}

void _DrawArc(int radiusXY, float startAngle, float eAngle,
              int &startXY, int &endXY, int &deltaXY, int flag)
{
    /////////////////////////
    /* formol zir barasase mokhtasate ghotbi ast.
  x = r*cos() , y =r*sin()
  x & y start(sx,sy) az roye zaviye shoro(startAngle) , x & y payan az zaviye payan(eAngle) mohasebeh mishavand.
  */
    float sxy = (1 == flag) ? (float)(radiusXY*cos((startAngle / 180.0f)*3.1415f)) : (float)(radiusXY*sin((startAngle / 180.0f)*3.1415f));
    if (sxy > 0.0f)
        sxy += 0.5f;
    else
        sxy -= 0.5f;

    startXY = (int)sxy;
    endXY = flag == 1 ? (int)(radiusXY*cos((eAngle / 180.0f)*3.1415f)) : (int)(radiusXY*sin((eAngle / 180.0f)*3.1415f));
    deltaXY;
    if (endXY - startXY != 0)
        deltaXY = (int)((endXY - startXY) / fabs((float)endXY - startXY));  /* deltaXY always is 1 or -1 */
    else
        deltaXY = 0;
    /////////////////////////
}

///////////////////////////////////////////////////////////////////
void DrawArc1(int x1, int y1, int x2, int y2, float startAngle, float endAngle, GUI_TYPE_COLOR color, int PenSiz1=20)
{
    //const double PI = M_PI;
    //LCDApi_PutRect1(x1, y1, x2, y2, 1);

    int PenSiz = PenSiz1;
    x1 += PenSiz/2, y1 += PenSiz/2, x2 -= PenSiz/2, y2 -= PenSiz/2;

    int centerX = (x1 + x2) / 2;
    int centerY = (y1 + y2) / 2;
    int dx = (x2 - x1);
    int dy = (y2 - y1);
    int radiusX = (abs(dx) / 2);
    int radiusY = (abs(dy) / 2);
    GUI_TYPE_COLOR bgColor;
    float distance, distance1;
    U8 red, green, blue;

    float angle = 0.0f;
    while ((angle + 90.0f) < startAngle)
        angle += 90.0f;
    while (angle < endAngle)
    {
        if (startAngle >= angle)
        {
            float eAngle;
            if (endAngle <= angle + 90.0f)
                eAngle = endAngle;
            else
                eAngle = angle + 90.0f;

#define ADD 0//1.5
            float ri = radiusX - (PenSiz + ADD) / 2;
            float ro = radiusX + (PenSiz + ADD) / 2;
            float riy = radiusY - (PenSiz + ADD) / 2;
            float roy = radiusY + (PenSiz + ADD) / 2;

            /* startX,startY => start point for draw arc
         endX, endY => end point for draw arc*/
            int startX, endX, deltaX, startY, endY, deltaY;
            _DrawArc(ri/*radiusX*/, startAngle, eAngle, startX, endX, deltaX, 1);
            _DrawArc(roy/*radiusY*/, startAngle, eAngle, startY, endY, deltaY, 0);

            /////////////////////////
            float afx[4];
            float afy[4];

            float fAngle0 = 0;// startAngle*GUI_PI / 180;
            float fAngle1 = 90 * GUI_PI / 180;;// eAngle*GUI_PI / 180;
            float sin0 = sin(fAngle0);
            float sin1 = sin(fAngle1);
            float cos0 = cos(fAngle0);
            float cos1 = cos(fAngle1);
            cos0 = fabs(cos0) < 0.0001 ? 0 : cos0;
            cos1 = fabs(cos1) < 0.0001 ? 0 : cos1;
            sin0 = fabs(sin0) < 0.0001 ? 0 : sin0;
            sin1 = fabs(sin1) < 0.0001 ? 0 : sin1;
            U32   ri2 = ri*ri;
            U32   ro2 = ro*ro;
            int yMax, yMin;
            afy[0] = ri*sin0;
            afy[1] = ro*sin0;
            afy[2] = ri*sin1;
            afy[3] = ro*sin1;
            afx[0] = ri*cos0;
            afx[1] = ro*cos0;
            afx[2] = ri*cos1;
            afx[3] = ro*cos1;
            yMin = ceil(afy[0]); //round to up. exm: ceil(15.08) => 16
            yMax = floor(afy[3]);//round to Dowm. exm: floor(15.98) => 15
            /////////////////////////

            if (deltaX != 0)
            {
                int oldY = startY; int xs = startX;
                int xss = radiusX;
                float yt, yt1;
                while (xs != endX)
                {
                    //xt = (float)(ri * sqrt(1.0f - (float)(ys*ys) / (float)(riy*riy)));
                    /*formol beyzi => (x^2/Rx^2)+(y^2/Ry^2)=1 ==> y = Ry*(sqrt(1-(x^2/Rx^2)) */
                    //yt = (float)(radiusY * sqrt(1.0f - (float)(xs*xs) / (float)(radiusX*radiusX)));
                    yt = (float)(riy * sqrt(1.0f - (float)(xs*xs) / (float)(ri*ri)));
                    yt1 = (float)((int)roy * sqrt(1.0f - (float)(xs*xs) / (float)(ro*ro)));
                    distance = (float)(yt - (int)yt);
                    distance1 = (float)(yt1 - (int)yt1);

                    ////////////////////////////////////
                    //int xMinDisp, xMaxDisp, xMin = 0, xMax = 0;
                    //_CalcX(&xMin, yt, ri2);
                    //_CalcX(&xMax, yt, ro2);
                    //if ((float)yt< afy[1]) {
                    //  xMaxDisp = _CalcInterSectLin(yt, afy[0], afy[1], afx[0], afx[1]);
                    //}
                    //else {
                    //  xMaxDisp = xMax;
                    //}
                    //if ((float)yt > afy[2]) {
                    //  xMinDisp = _CalcInterSectLin(yt, afy[2], afy[3], afx[2], afx[3]);
                    //}
                    //else {
                    //  xMinDisp = xMin;
                    //}
                    //////////////////////
                    //if (abs(oldY - (int)yt) < 2)
                    {
                        int Sx = (deltaX < 0) ? 1 : -1;  /* Sign X */
                        SetPointArc(centerX + xs, centerY + (int)yt1*(Sx), color, distance1, (1.0f - distance1));      //Arc bozorgtar
                        SetPointArc(centerX + xs, centerY + (int)(yt1 +1)*(Sx), color, (1.0f - distance1), distance1); //Arc bozorgtar

                        SetPointArc(centerX + xs, centerY + (int)yt*(Sx), color, distance, (1.0f - distance));       //Arc kochectar
                        SetPointArc(centerX + xs, centerY + (int)(yt+1)*(Sx), color, (1.0f - distance), distance);   //Arc kochectar
                    }
                    oldY = (int)yt;
                    xs += deltaX;
                    xss += deltaX;
                }
            }

            if (deltaY != 0)
            {
                int oldX = startX; int ys = startY;
                float xt,  xt1;
                //for (/* ys = startY*/; ys < startY+yMax+PenSiz/2; )
                while (ys != endY)
                //while (ys < endY)
                {
                    //xt = (float)(radiusX * sqrt(1.0f - (float)(ys*ys) / (float)(radiusY*radiusY)));
                    xt = (float)(ri * sqrt(1.0f - (float)(ys*ys) / (float)(riy*riy)));
                    xt1 = (float)(ro * sqrt(1.0f - (float)(ys*ys) / (float)(roy*roy)));
                    distance = (float)(xt - (int)xt);
                    distance1 = (float)(xt1 - (int)xt1);

                    int yss = ( ys);
                    ////////////////////////////////////
                    int xMinDisp, xMaxDisp, xMin = 0, xMax = 0;
                    _CalcX(&xMin, yss, ri2);
                    _CalcX(&xMax, yss, ro2);
                    if ((float)yss< afy[1]) {
                        xMaxDisp = _CalcInterSectLin(ys, afy[0], afy[1], afx[0], afx[1]);
                    }
                    else {
                        xMaxDisp = xMax;
                    }
                    if ((float)yss > afy[2]) {
                        xMinDisp = _CalcInterSectLin(ys, afy[2], afy[3], afx[2], afx[3])-1;// +(radiusX - PenSiz / 2);
                    }
                    else {
                        xMinDisp = xMin;
                    }
                    //////////////////////

                    int Sy = (deltaY > 0) ? 1 : -1;   /* Sign Y */

                    //if (abs(oldX - (int)xt) <5)
                    {
                        if(1)//if (((float)(yMax - ys) > afy[1]) || ((float)(yMax - ys) < afy[2]))
                        {
                            // SetPointArc(centerX + (xt1+1)*(Sy), centerY + ys, color, (1.0f - distance1), distance1);
                            //SetPointArc(centerX + (xt1)*(Sy),    centerY + ys, color, distance1, (1.0f - distance1));

                            //SetPointArc(centerX + xMinDisp*(Sy), centerY + ys, color, distance, (1.0f - distance));
                            //SetPointArc(centerX + (xMinDisp+1)*(Sy), centerY + ys, color, (1.0f - distance), distance);

                            SetPointArc(centerX + (xt1 + 1)*(Sy), centerY + ys, color, (1.0f - distance1), distance1);
                            SetPointArc(centerX + (xt1)*(Sy), centerY + ys, color, distance1, (1.0f - distance1));

                            SetPointArc(centerX + xMinDisp*(Sy), centerY + ys, color, distance, (1.0f - distance));
                            SetPointArc(centerX + (xMinDisp + 1)*(Sy), centerY + ys, color, (1.0f - distance), distance);
                        }
                    }
                    //LCD_DrawLine(centerX + (xMinDisp+1)*(Sy), centerY + ys, centerX + (xt1 )*(Sy), centerY + ys, WHITE24);
                    //LCDApi_PutLineHor(centerX + (xMinDisp +1)*(Sy), centerX + (xt1)*(Sy), centerY + ys, WHITE24);
                    LCD_DrawLine1(centerX + (xMinDisp +1)*(Sy), centerY + ys, centerX + (xt1)*(Sy), centerY + ys, BLACK24);
                    oldX = (int)xt;
                    ys += deltaY;
                    yss += deltaY;
                }
            }
        }

        angle += 90.0f;
        startAngle = angle;
    }
    //LCDApi_PutRect1(x1, y1, x2, y2,1);
}


//////////////////////////////////////////
//////////////////////////////////////////

#define FONT_TEST 1

#if (FONT_TEST==1)
#define FONT_NAME(x) #x
#include "Font.hpp"
#include <QStringList>
#include <QDateTime>

void testFont2()
{
    GUI_Rect Rect = {00,GUI_LCD_LENGTH-40,50,GUI_LCD_HEIGHT };
    class Font Font;
    Font.SetProperty(GUI_BITMAP_TRANSPARENT);
    Font.ClearProperty(GUI_BITMAP_TRANSPARENT);
    Font.SetProperty(GUI_FONT_NONE_WRAP);
    //Font.SetFont(&GUI_VH_UCFontAA4Vazirmatn_Thin60);
    //Font.SetFont(&GUI_VH_UCFontVazirmatn_Thin48);
    Font.SetTextColor(BLACK24);
    Font.SetTextBgColor(WHITE24);

    Font.SetDirection(GUI_FONT_DIR_RTL);
    int a= 180;

    QStringList englishHeader = {"Date", "Time", "Rec Mode", "Rec Time", "long Lead", "Speed", "Gain", "Filter", "Pace", "Measurment", "Power",
                   "PACS", "Smart", "Save"};
    QStringList persianHeader = {"تاریخ", "ساعت", "مد رکوردر","زمان رکورد", "لید پیوسته", "سرعت", "اندازه", "فیلتر", "پیس", "اندازه گیری", "برق", "پکس", "رکورد هوشمند", "ذخیره سازی"};

    QStringList englishHeaderValue;
    englishHeaderValue << QString(": ")+QDateTime::currentDateTime().date().toString();
    englishHeaderValue << QString(": ")+QDateTime::currentDateTime().time().toString();
    englishHeaderValue << QString(": ")+"Normal Auto 12";
    englishHeaderValue << QString(": ")+"3 Sec";
    englishHeaderValue << QString(": ")+"---";
    englishHeaderValue << QString(": ")+"12.5 mm/s";
    englishHeaderValue << QString(": ")+"10 mm/mv";
    englishHeaderValue << QString(": ")+"Drift-150-HUM";
    englishHeaderValue << QString(": ")+"OFF";
    englishHeaderValue << QString(": ")+"OFF";
    englishHeaderValue << QString(": ")+"AC";
    englishHeaderValue << QString(": ")+"Unknown";
    englishHeaderValue << QString(": ")+"ON";
    englishHeaderValue << QString(": ")+FONT_NAME(GUI_VH_UCFontVazirmatn_ExtraLight43)+" ON ۰۱۲۳۴۵۶۷۸۹۰";

    QStringList persianHeaderValue;
    persianHeaderValue << QString(": ")+QDateTime::currentDateTime().date().toString();
    persianHeaderValue << QString(": ")+QDateTime::currentDateTime().time().toString();
    persianHeaderValue << QString(": ")+"نرمال اتوماتیک ۱۲";
    persianHeaderValue << QString(": ")+"۳ ثانیه";
    persianHeaderValue << QString(": ")+"---";
    persianHeaderValue << QString(": ")+"۱۲.۵ mm/s";
    persianHeaderValue << QString(": ")+"10 mm/mv";
    persianHeaderValue << QString(": ")+"Drift-150-HUM";
    persianHeaderValue << QString(": ")+"OFF";
    persianHeaderValue << QString(": ")+"OFF ل ا ج ض غ و ییی";
    persianHeaderValue << QString(": ")+"AC";
    persianHeaderValue << QString(": ")+FONT_NAME(GUI_VH_UCFontVazirmatn_ExtraLight43)+" Unknown";
    persianHeaderValue << QString(": ")+"ON 1234567890";
    persianHeaderValue << QString(": ")+"ON ABCDEFGHIJKLMNOPQRSTUVWYZX";

    Font.SetDirection(GUI_FONT_DIR_LTR);
    for(int i=0; i<englishHeader.size(); i++)
    {
        Font.SetFont(&GUI_VH_UCFontVazirmatn_Medium48);//GUI_VH_UCFontVazirmatn_Light60);
        Font.PutTextInRect((GUI_CONST char *)englishHeader[i].toStdString().c_str(), Rect, GUI_ALIGN_LEFT);

        Font.SetFont(&GUI_VH_UCFontDubai_Light47);
        Font.PutsMaxLen((GUI_CONST char *)englishHeaderValue[i].toStdString().c_str());
        Rect.y0 += 40;
    }

    Font.SetDirection(GUI_FONT_DIR_RTL);
    Rect.y0 += 40;
    Font.SetFont(&GUI_VH_UCFontVazirmatn_Light60);
    Font.PutTextInRect("تنظیمات:", Rect, GUI_ALIGN_LEFT);
    Rect.y0 += 50;
    for(int i=0; i<persianHeader.size(); i++)
    {
        int h = (GUI_VH_UCFontVazirmatn_Light60.Height - GUI_VH_UCFontVazirmatn_Thin78.Height)/2;
        Font.SetFont(&GUI_VH_UCFontVazirmatn_Medium48);
        Font.PutTextInRect((GUI_CONST char *)persianHeader[i].toStdString().c_str(), Rect, GUI_ALIGN_LEFT);

        Font.SetFont(&GUI_VH_UCFontVazirmatn_ExtraLightItalic43);//GUI_VH_UCFontDubai_Light58);//GUI_VH_UCFontDubai_Light42);//GUI_VH_UCFontVazirmatn_ExtraLight43);
        Font.PutsMaxLen((GUI_CONST char *)persianHeaderValue[i].toStdString().c_str());
        Rect.y0 += 40;//+h;
    }

//    Font.PutTextInRect("نام دکتر: پویندگان راه سعادت\r\
//گروه خونی، شبکه، ضربان قلب\r\
//تنظیمات، گین\r\
//ساعت و تاریخ\r\
//سرعت:12.5\r\
//فیلتر: EMG\r\
//قد: ۱۸۰\r\
//نام بیمار: Mohammad\r\
//وزن، سن: 1234567890\r\
//اطلاعات بیمار\r\
//1234567890", Rect, GUI_ALIGN_LEFT);// \uF053 \uF041 \uF055

//    Rect.y0 += 480;
//    Font.SetFont(&GUI_VH_UCFontVazirmatn_Light60);//GUI_VH_UCFontVazirmatn_Light48);
//    Font.PutTextInRect("نام دکتر: پویندگان راه سعادت\r\
//گروه خونی، شبکه، ضربان قلب\r\
//تنظیمات، گین\r\
//ساعت و تاریخ\r\
//سرعت:12.5\r\
//فیلتر: EMG\r\
//قد: ۱۸۰\r\
//نام بیمار: Mohammad\r\
//وزن، سن: 1234567890\r\
//اطلاعات بیمار\r\
//1234567890", Rect, GUI_ALIGN_LEFT);// \uF053 \uF041 \uF055


//QString ss = QString("م")+QString::number(a) ;
//        Font.PutTextInRect((GUI_CONST char *)ss.toStdString().c_str(), Rect, GUI_ALIGN_LEFT);
    //Rect.y0 += 60;
    //Font.PutTextInRect("ABCDEFGHIJKL  محمد شکری", Rect, GUI_TEXTALIGN_HCENTER);

    Rect.y0 = 1400;
    DrawArc1(50, Rect.y0, 200, Rect.y0+150, 0, 360, BLACK24,10);
    putMeminFile2();
    putMeminFileHex();
}

void testFont()
{
    GUI_Rect Rect = {0,GUI_LCD_LENGTH,50,GUI_LCD_HEIGHT };
    //GUI_Rect Rect1 = {0,GUI_LCD_LENGTH,0,GUI_LCD_HEIGHT };
    class Font Font;
    Font.SetProperty(GUI_BITMAP_TRANSPARENT);
    Font.ClearProperty(GUI_BITMAP_TRANSPARENT);
    Font.SetProperty(GUI_FONT_NONE_WRAP);
    //Font.SetFont(&GUI_VH_UCFontAA4Tahoma30);
    Font.SetFont(&GUI_VH_UCFontAA4B_Titr34);
    Font.SetTextColor(BLACK24);
    Font.SetTextBgColor(WHITE24);
    //Font.PutsWrap("1234567890 پویندگان راه سعادت", Rect);


    Font.SetFont(&GUI_VH_UCFontAA4Symbols180);
    Font.PutsWrap("\uF050 \uF041 \uF04A \uF041 \uF04B \uF041 \uF052 \uF041 \uF056 \uF041 \uF05A \uF041 \uF042 \uF055", Rect);// \uF053 \uF041 \uF055

    Rect.y0 += 80;
    Font.SetFont(&GUI_VH_UCFontAA4Arial55);
    Font.PutsWrap("POYANDEGAN rah saadat 1 2 3 4 567890", Rect);

    Rect.y0 += 45;
    Font.SetFont(&GUI_VH_UCFontAA4Arial85);
    Font.PutsWrap("1234567890", Rect);

    Rect.y0 += 70;
    Font.SetFont(&GUI_VH_UCFontAA4B_Titr60);
    Font.PutsWrap("پویندگان راه سعادت --- الکتروکاردیوگراف 1 2 3 4 5 6 7 8 9 0", Rect);


    Rect.y0 += 40;
    Font.SetFont(&GUI_VH_UCFontAA4persian_sols_280);
    Font.PutsWrap("پویندگان راه سعادت --- الکتروکاردیوگراف 1 2 3 4 5 6 7 8 9 0", Rect);

    Rect.y0 += 60;
    Font.SetFont(&GUI_FH_UCFontB_Roya40);
    Font.PutsWrap("پویندگان راه سعادت --- الکتروکاردیوگراف 1 2 3 4 5 6 7 8 9 0", Rect);

    Rect.y0 += 40;
    Font.SetFont(&GUI_VH_UCFontTahoma30);
    Font.PutsWrap("بویندگان راه سعادت --- الکتروکاردیوگراف 1 2 3 4 5 6 7 8 9 0", Rect);


    Rect.y0 += 30;
    Font.SetFont(&GUI_VH_UCFontAA4ZARGHAN_MOALA75);
    Font.PutsWrap("بویندگان راه سعادت --- الکتروکاردیوگراف 1 2 3 4 5 6 7 8 9 0", Rect);


    Rect.y0 += 50;
    Font.SetFont(&GUI_VH_UCFontAA4Tahoma50);
    Font.PutsWrap("پویندگان راه سعادت --- الکتروکاردیوگراف", Rect);

    Rect.y0 += 50;
    Font.PutsWrap("پویندگان راه سعادت  ELECTROcardiograph", Rect);

    Rect.y0 += 50;
    Font.PutsWrap("123456789ABCDEFGHJKILMNOPQRSTWXYZ", Rect);

    Rect.y0 += 50;
    Font.PutsWrap("!@#$%^&*()~{}[]\?/.,:\"\'", Rect);

    Rect.y0 += 50;
    Font.PutsWrap("french: Paramètres, Joyeux Aï", Rect); //OK, french

    Rect.y0 += 50;
    Font.PutsWrap("Polish: cześć jak się masz, Szczęśliwa", Rect); //OK, Polish

    Rect.y0 += 50;
    Font.PutsWrap("portuguese: Configurações, Rússia, Informação", Rect);// OK, portuguese

    //Rect.y0 += 50;
    //Font.PutsWrap("Armenian: Հիվանդի մասին տեղեկատվություն", Rect); //OK, Armenian

    //Rect.y0 += 50;
    //Font.PutsWrap("Azerbaijani: Bayramınız mübarək", Rect); //Ok, Azerbaijani

    Rect.y0 += 50;
    Font.PutsWrap("irish: Rúis, tá an aimsir chomh maith sa Rúis", Rect);//OK, irish

    Rect.y0 += 50;
    Font.PutsWrap("check: Rus, oč lepší Rus, Šťastný, Ujednání", Rect);//OK Czech(check)

    Rect.y0 += 50;
    Font.PutsWrap("Swedish: Ryska, hur mycket bättre ryska", Rect);//OK, Swedish

    Rect.y0 += 50;
    Font.PutsWrap("Tatar: Рус, күпме яхшырак урыс", Rect); //OK Tatar

    Rect.y0 += 50;
    Font.PutsWrap("russian: Информация о пациенте", Rect); //OK, russian, cyrillic

    Rect.y0 += 50;
    Font.PutsWrap("turkish: çok güzel", Rect);      //OK, turkish

    Rect.y0 += 50;
    Font.PutsWrap("german: Fröhliches Eid", Rect);  //OK, german

    Rect.y0 += 50;
    Font.PutsWrap("dutch: Patiënt informatie", Rect);//OK, dutch

    Rect.y0 += 50;
    Font.PutsWrap("italian: il tempo è così bello in Russia", Rect); //OK, italian

    Rect.y0 += 50;
    Font.PutsWrap("greek: Ρωσία, ο καιρός είναι τόσο καλός στη", Rect); //OK, greek

    Rect.y0 += 50;
    Font.PutsWrap("spanish: feliz año nuevo, año estás", Rect); //OK, spanish

    Rect.y0 += 50;

    grid(Rect.x0+000, Rect.y0, 20,10);

   // (int x1, int y1, int x2, int y2,
    DrawArc1(50, Rect.y0, 200, Rect.y0+150, 0, 360, BLACK24,10);
    DrawArc1(250, Rect.y0, 400, Rect.y0+150, 0, 270, BLACK24,15);
    DrawArc1(450, Rect.y0, 600, Rect.y0+150, 90, 270, BLACK24,5);
    DrawArc1(650, Rect.y0, 750, Rect.y0+150, 0, 360, BLACK24,10);

    Rect.y0 += 160;
    LCDApi_PutRect1(0, Rect.y0, 200, Rect.y0+120, 3);
    LCDApi_PutRect1(250, Rect.y0, 550, Rect.y0+120, 5);
    LCDApi_PutRect1(600, Rect.y0, 900, Rect.y0+50, 8);

    Rect.y0 += 130;
    for(int i=0; i<100;i++){
        LCD_DrawLine1(0+i, Rect.y0, 100+i, Rect.y0+100, BLACK24);
    }

    for(int i=0; i<20;i++){
        LCD_DrawLine1(120+i, Rect.y0, 220+i, Rect.y0+100, BLACK24);
    }

    for(int i=0; i<20;i++){
        LCD_DrawLine1(250+i, Rect.y0, 350+i, Rect.y0+50, BLACK24);
    }

    for(int i=0; i<6;i++){  //hor
        LCD_DrawLine1(400, Rect.y0+i, 900, Rect.y0+i, BLACK24);
    }

    for(int i=0; i<12;i++){
        LCD_DrawLine1(950+i, Rect.y0-100, 950+i, Rect.y0+50, BLACK24);
    }
    //DrawArc1(50, Rect.y0, 450, Rect.y0+200, 0, 360, BLACK24);
    //DrawArc1(400, Rect.y0, 700, Rect.y0+200, 0, 270, BLACK24);
    //DrawArc1(750, Rect.y0, 1000, Rect.y0+200, 90, 270, BLACK24);
    //Font.PutsWrap("开斋节快乐     俄罗斯的天气真好", Rect); //OK,chinese(simplified) we have not this language code in table of '_DetectLang()' function
    //Font.PutsWrap("俄羅斯，俄羅斯的天氣真好", Rect); //not compeletlly OK, ,chinese(Traditional) , (Smiley_Sans font have not all character or chinese(Traditional) language but this font sustem full complatlly is ok).
    //Font.PutsWrap("러시아어, 얼마나 더 나은 러시아어", Rect);



    //Font.PutsWrap("فروردین - اردیبهشت", Rect);
    //LCDApi_PutRect1(2, 2, 100, 100, 5);
    //LCDApi_PutRect1(10, 13, 12, 200, 1);
    //LCDApi_PutRect1(10, 15, 200, 18, 3);   //ofoghi
    //LCD_DrawLine1(0,0,7,0, BLACK24);      //Horizental
    //LCD_DrawLine1(0,1,7,1, BLACK24);
    //LCD_DrawLine1(0,99,99,99, BLACK24);
    //LCD_DrawLine1(0,119,99,119, BLACK24);

    //LCD_DrawLine1(0,0,0,19, BLACK24);    //vertical
    //LCD_DrawLine1(1,0,1,19, BLACK24);

    //putVerLine();
    putMeminFile2();
    putMeminFileHex();
}

#endif

#include "AA.h"


GUI_TYPE_COLOR AA4Pixel(GUI_TYPE_COLOR BkColor , GUI_TYPE_COLOR Color , U8 Intens)
{
  /* Calc Color seperations for FgColor first */
  U32 R = (Color&0xff)*Intens;
  U32 G = (Color&0xff00)*Intens;
  U32 B = (Color&0xff0000)*Intens;
  /* Add Color seperations for BkColor */
  Intens = 15-Intens;
  R += (BkColor&0xff)*Intens;
  G += (BkColor&0xff00)*Intens;
  B += (BkColor&0xff0000)*Intens;
  R = (R/15)&0xff;
  G = (G/15)&0xff00;
  B = (B/15)&0xff0000;
  Color = R+G+B;
  return Intens<=8 ? BLACK24 : WHITE24;
  //return Color;
  //return BLACK24;

}

GUI_TYPE_COLOR AA8Pixel(GUI_TYPE_COLOR BkColor , GUI_TYPE_COLOR Color , U8 Intens)
{
  /* Calc Color seperations for FgColor first */
  U32 R = (Color&0xff)*Intens;
  U32 G = (Color&0xff00)*Intens;
  U32 B = (Color&0xff0000)*Intens;
  /* Add Color seperations for BkColor */
  Intens = 255-Intens;
  R += (BkColor&0xff)*Intens;
  G += (BkColor&0xff00)*Intens;
  B += (BkColor&0xff0000)*Intens;
  R = (R/255)&0xff;
  G = (G/255)&0xff00;
  B = (B/255)&0xff0000;
  Color = R+G+B;
  return Color;
}

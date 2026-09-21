#ifndef __GUI_MBITMAP_H_
#define __GUI_MBITMAP_H_

//#include "RTL.h"
#include "PortGUI.h"
#include "GUIBitmap.h"


class MBitmap: protected Bitmap     /* Monochrome Bitmap*/
{
         public:
					      MBitmap(void);
				        ~MBitmap(void);
				        void Write(GUI_Bitmap *pBmap, GUI_Point *p);
				        void SetColor1(GUI_TYPE_COLOR color);
                void SetColor2(GUI_TYPE_COLOR color);
                void SetColors(GUI_TYPE_COLOR FgColor, GUI_TYPE_COLOR BkColor);
                GUI_TYPE_COLOR GetColor1(void);
                GUI_TYPE_COLOR GetColor2(void);
         
				 private:
					      //GUI_Bitmap Bmap;
				 
         protected:
				        MpixelColor Color;
					 
};

	  

#endif
	
	
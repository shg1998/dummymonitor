#ifndef __GUI_CBITMAP_H_
#define __GUI_CBITMAP_H_

//#include "RTL.h"
#include "PortGUI.h"
#include "GUIBitmap.h"

class CBitmap: public Bitmap     /* Color Bitmap*/
{
         public:
					      CBitmap(void);
				        ~CBitmap(void);
				        void Write(GUI_Bitmap *Bmap, GUI_Point *p);
				 
				 private:
					      GUI_Bitmap Bmap;
				 
         protected:
					 
};

	  


#endif

	
	
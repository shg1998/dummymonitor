#ifndef __WIDGET_FONT_H_
#define __WIDGET_FONT_H_

//#include "GuiFont.hpp"
#include "Font.hpp"
/*******************************************************************************
********************************************************************************
                       GUI FONT CLASS 
********************************************************************************
*******************************************************************************/
class WidgetFont//:public GUIFont
   {
         public:
                  //GUIFont Font;
                  class Font Font;
                  WidgetFont(void);
                  ~WidgetFont(void);
                  //void SetTextAlign();

         protected: //baraye inkeh widget ha darone class khod betavanad be in tavabe dastresi dashteh bashand. 
                  void SetCursorX(GUI_TYPE_X x);
                  void SetCursorY(GUI_TYPE_Y y);
                  void SetCursor(GUI_TYPE_X x, GUI_TYPE_Y y); 

                  void PutTextInLine(GUI_CONST char GUI_PTR *str, GUI_Rect r, U8 Align);
                  void PutTextInLine(GUI_CONST char GUI_PTR *str, GUI_TYPE_X x0, GUI_TYPE_Y y0, GUI_TYPE_X x1, GUI_TYPE_Y y1, U8 Align);
                  void PutTextInRect(GUI_CONST char GUI_PTR *str, /*GUI_CONST */GUI_Rect r, U8 Align);
                  U32  GetTxtPixelSize(GUI_CONST char GUI_PTR *str);

                  void PutChar(U16 c);

                  //U8 Align;
         private:

   };


#endif
   
	  

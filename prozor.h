//---------------------------------------------------------------------------

#ifndef prozorH
#define prozorH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.ExtCtrls.hpp>
#include "pomocna.h"
#include <vector>
#include <list>
//---------------------------------------------------------------------------
class TForm1 : public TForm
{
__published:	// IDE-managed Components
	TImage *Slika;
	TButton *ButtonOcisti;
	TEdit *TextKoordinate;
	void __fastcall SlikaMouseDown(TObject *Sender, TMouseButton Button, TShiftState Shift,
		  int X, int Y);
	void __fastcall ButtonOcistiClick(TObject *Sender);
	void __fastcall SlikaMouseMove(TObject *Sender, TShiftState Shift, int X, int Y);
private:	// User declarations
// Global Variables
	std::vector<vector<Tacka>> poligoni;
	std::vector<Tacka> intersectionPoints;
	bool zavrsen_poligon;
public:		// User declarations
	__fastcall TForm1(TComponent* Owner);
	void __fastcall CheckIntersections();
	void __fastcall CheckIntersectionsSporo();
	void processIntersection(Duz* d1, Duz* d2, double x_sweep,std::priority_queue<Event>& eventQueue, int ind1, int ind2);
};
//---------------------------------------------------------------------------
extern PACKAGE TForm1 *Form1;
//---------------------------------------------------------------------------
#endif

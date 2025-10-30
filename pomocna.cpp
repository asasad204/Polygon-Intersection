//---------------------------------------------------------------------------

#pragma hdrstop

#include "pomocna.h"
//---------------------------------------------------------------------------

int Orijentacija(Tacka A, Tacka B, Tacka C) {
	double p = A.x * (B.y - C.y) + B.x * (C.y - A.y) + C.x * (A.y - B.y);
	if (p > 0) {
		return -1;
	}
	if (p < 0) {
		return 1;
	}
	return 0;
}


void Duz::Crtaj(TImage* Slika, TColor boja, int velicina) {
	Slika->Canvas->Brush->Color=boja;
	Slika->Canvas->Pen->Color=boja;
	// A.Crtaj(Slika, boja, velicina);
	// B.Crtaj(Slika, boja, velicina);

	Slika->Canvas->MoveTo(A.x, A.y);
	Slika->Canvas->LineTo(B.x, B.y);

	Slika->Canvas->Brush->Color=clBlack;
    Slika->Canvas->Pen->Color=clBlack;
}

void iscrtajPoligon(vector<Tacka> &tacke, TImage *Slika) {

	for(int i=0; i < tacke.size(); i++) {
		tacke[i].Crtaj(Slika, clBlue);
		int naredna = (i + 1) % tacke.size();
		Duz(tacke[i], tacke[naredna]).Crtaj(Slika);
	}
}

Tacka presjekPravih(Duz d1, Duz d2) {
	Tacka A=d1.A, B=d1.B, C=d2.A, D=d2.B;

    // Line AB represented as a1x + b1y = c1
	double a1 = B.y - A.y;
	double b1 = A.x - B.x;
	double c1 = a1*(A.x) + b1*(A.y);

    // Line CD represented as a2x + b2y = c2
	double a2 = D.y - C.y;
	double b2 = C.x - D.x;
	double c2 = a2*(C.x)+ b2*(C.y);

	double determinant = a1*b2 - a2*b1;

	if (determinant == 0)
	{
        // The lines are parallel. This is simplified
        // by returning a pair of FLT_MAX
		return Tacka(INT_MAX, INT_MAX);
    }
    else
    {
        double x = (b2*c1 - b1*c2)/determinant;
        double y = (a1*c2 - a2*c1)/determinant;
		return Tacka(x, y);
	}
}


#pragma package(smart_init)

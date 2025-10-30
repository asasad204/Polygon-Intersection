//---------------------------------------------------------------------------

#ifndef pomocnaH
#define pomocnaH
#include <algorithm>
#include <utility>
#include <vector>
#include <list>
#include <queue>
#include <set>
using namespace std;

//---------------------------------------------------------------------------
	   const double EPS = 1e-2;
class Tacka {
public:
	int x, y;

	Tacka(int x = 0, int y = 0) : x(x), y(y) {}

	bool operator==(const Tacka &other) const {
		return x == other.x && y == other.y;
	}

	bool operator!=(const Tacka &other) const {
		return !(*this == other);
	}

    bool operator<(const Tacka &other) const {
		if (x != other.x) return x < other.x;
		return y > other.y;
	}

	double distance(const Tacka &other) const {
		return sqrt((x - other.x) * (x - other.x) + (y - other.y) * (y - other.y));
	}

	Tacka operator-(const Tacka &other) const {
        return Tacka(x - other.x, y - other.y);
	}

	void Crtaj(TImage *canvas, TColor color = clBlack) const {
		canvas->Canvas->Brush->Color = color;
		canvas->Canvas->Ellipse(x - 3, y - 3, x + 3, y + 3);
	}
};


int Orijentacija(Tacka, Tacka, Tacka);


struct Duz {
	Tacka A, B;
	Duz(Tacka a, Tacka b): A(a), B(b) {
		if (B < A) {
			swap(A, B);
		}
	}

	bool operator<(const Duz& other) const {
		if (A != other.A) return A < other.A;
		return B < other.B;
	}
	void Crtaj(TImage*, TColor = clBlack, int velicina = 3);
	bool horizontalna();
	bool vertikalna();
};

void iscrtajPoligon(vector<Tacka>&, TImage*);
Tacka presjekPravih(Duz, Duz);

bool daLiSeDuziSijeku(Duz d1, Duz d2) {
	bool uslov1 = (Orijentacija(d2.A, d2.B, d1.A) != Orijentacija(d2.A, d2.B, d1.B));
	bool uslov2 = (Orijentacija(d1.A, d1.B, d2.A) != Orijentacija(d1.A, d1.B, d2.B));
	return uslov1 && uslov2;
}

struct Event {
	Tacka point;
	pair<Duz*, Duz*> segmenti;
	pair<int, int>  polygonIndex;
	Event(Tacka p, pair<Duz*, Duz*> s, pair<int, int> ind) : point(p), segmenti(s), polygonIndex(ind) {}

	bool operator<(const Event& e) const {
		return point.x > e.point.x;
	}
};
struct SegmentComparator {

	bool operator()(pair<Duz*, int> d1, pair<Duz*, int> d2) const {
		if (d1.first->A == d2.first->A) {
			return Orijentacija(d1.first->A, d1.first->B, d2.first->B) < 0;
		}
		if(d1.first->A < d2.first->A) {
			return Orijentacija(d1.first->A, d1.first->B, d2.first->A) < 0;
		}
		else {
			return Orijentacija(d2.first->A, d2.first->B, d1.first->A) > 0;
		}
	}
};

#endif

#include <vcl.h>
#include <queue>
#include <set>
#include <vector>
#include <cmath>
#include <memory>
#include<algorithm>
#pragma hdrstop
#include "prozor.h"

#pragma package(smart_init)
#pragma resource "*.dfm"
TForm1 *Form1;

__fastcall TForm1::TForm1(TComponent* Owner) : TForm(Owner) {
	zavrsen_poligon = false;
    Slika->Canvas->Brush->Color = clWhite;
    Slika->Canvas->FillRect(TRect(0, 0, Slika->Width, Slika->Height));
    Slika->Canvas->Brush->Color = clBlack;
	Slika->Canvas->FrameRect(TRect(0, 0, Slika->Width, Slika->Height));
}

void __fastcall TForm1::ButtonOcistiClick(TObject *Sender) {
	Slika->Canvas->Brush->Color = clWhite;
	Slika->Canvas->FillRect(TRect(0, 0, Slika->Width, Slika->Height));
    Slika->Canvas->Brush->Color = clBlack;
	Slika->Canvas->FrameRect(TRect(0, 0, Slika->Width, Slika->Height));
	poligoni.clear();
	intersectionPoints.clear();
	zavrsen_poligon = false;

}

double Distance(const Tacka &a, const Tacka &b) {
    return sqrt((a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y));
}

void __fastcall TForm1::SlikaMouseDown(TObject *Sender, TMouseButton Button, TShiftState Shift, int X, int Y) {
	Tacka nova = Tacka(X, Y);

	if (!poligoni.empty() && poligoni.back().size() > 2 && Distance(nova, poligoni.back()[0]) < 10) {
		Duz d = Duz(poligoni.back().back(), poligoni.back()[0]);
		d.Crtaj(Slika);
		zavrsen_poligon=true;
		if(poligoni.size()>1)
		CheckIntersections();



	} else {
		if (zavrsen_poligon || poligoni.empty()) {
			poligoni.push_back(vector<Tacka>());
			zavrsen_poligon = false;
		}
		poligoni.back().push_back(nova);

        if (poligoni.back().size() > 1) {
			Duz d = Duz(poligoni.back().back(), poligoni.back()[poligoni.back().size() - 2]);
			d.Crtaj(Slika);
        }
        nova.Crtaj(Slika, clBlue);
    }
}
//---------------------------------------------------------------------------
void __fastcall TForm1::SlikaMouseMove(TObject *Sender, TShiftState Shift, int X, int Y) {
	string koordinate = "X: " + to_string(X) + " Y: " + to_string(Y);
	TextKoordinate->Text = koordinate.c_str();
}
// Funkcija za obradu presjeka dviju duzi
void TForm1::processIntersection(Duz* d1, Duz* d2, double x_sweep,
	std::priority_queue<Event>& eventQueue, int ind1, int ind2)
{
	// Provjeravamo da li se dvije duzi sijeku
	if(daLiSeDuziSijeku(*d1, *d2)) {
		Tacka intersect = presjekPravih(*d1, *d2);

		// Ako je presjek unutar raspona (veci ili jednak od x_sweep) i duzi pripadaju razlicitim poligonima
		if (intersect.x >= x_sweep && ind1 != ind2) {
			// Upisuje presjek ako pripadaju razlicitim poligonima
			if (ind1 != ind2) {
				intersectionPoints.push_back(intersect);  // Spremamo presjek
			}

			// Dodajemo prresjek u eventQueue
			eventQueue.push(Event(intersect, {d1, d2}, {ind1, ind2}));
		}
	}
}

// Funkcija za provjeru presjeka svih poligona
void __fastcall TForm1::CheckIntersections() {
	intersectionPoints.clear();  // Očisti prethodno pohranjene presjeke
	vector<pair<unique_ptr<Duz>, int>> edges;  // Spremi dinamički alocirane duzi

	// Prikupljaj sve duzi iz svih poligona
	int k = 0;
	for (auto& polygon : poligoni) {
		for (size_t j = 0; j < polygon.size(); ++j) {
			Tacka a = polygon[j];
			Tacka b = polygon[(j + 1) % polygon.size()];
			edges.push_back({make_unique<Duz>(a, b), k});  // Dodajemo duz u listu
		}
		k++;
	}

	priority_queue<Event>  eventQueue;  // Red čekanja za događaje
	for (auto& edge : edges) {
		// Dodaj početne i završne taačke duzi u red čekanja
		eventQueue.push(Event(edge.first->A, {edge.first.get(), nullptr}, {edge.second, -1}));
		eventQueue.push(Event(edge.first->B, {edge.first.get(), nullptr}, {edge.second, -1}));
	}

	set<pair<Duz*, int>, SegmentComparator> status;  // Set za praćenje aktivnih segmenata
	while (!eventQueue.empty()) {
		Event e = eventQueue.top();  // Uzmi sljedeći događaj iz reda
		auto tacka = e.point;
		auto trenutna = e.segmenti.first;
		auto druga = e.segmenti.second;
		auto polIndex = e.polygonIndex.first;
		auto polIndex2 = e.polygonIndex.second;
		eventQueue.pop();  // Ukloni obrađeni događaj

		// Ako je trenutni segment početak duzi, dodaj ga u status
		if (druga == nullptr && trenutna->A == tacka) {   // Početak duzi
			auto it = status.insert({trenutna, polIndex}).first;
			auto prev = it;
			auto next = it;
			if (status.size() > 1) {
				if (it == status.begin()) {
					next++;
					processIntersection(it->first, next->first, e.point.x, eventQueue, it->second, next->second);
				}
				else if (it == --status.end()) {
					--prev;
					processIntersection(prev->first, it->first, e.point.x, eventQueue, prev->second, it->second);
				}
				else {
					next++;
					--prev;
					processIntersection(prev->first, it->first, e.point.x, eventQueue, prev->second, it->second);
					processIntersection(it->first, next->first, e.point.x, eventQueue, it->second, next->second);
				}
			}
		} else if (druga == nullptr && trenutna->B == tacka) {  // Kraj duzi
			auto it = status.find({trenutna, polIndex});
			if (it == status.end()) {
				continue;
			}
			if (it != status.begin() && it != --status.end()) {
				auto prev = it;
				prev--;
				auto next = it;
				next++;
				processIntersection(prev->first, next->first, e.point.x, eventQueue, prev->second, next->second);
			}

			// Ukloni segment iz statusa
			status.erase(it);
		}
		else {
			// Obrada presjeka između dva segmenta
			auto it1 = status.find({trenutna, polIndex});
			auto it2 = status.find({druga, polIndex2});

			if (it1 == status.end() || it2 == status.end()) {
				continue;
			}

			// Ukloni oba segmenta iz statusa
			status.erase(it1);
			status.erase(it2);

			// Stvori nove duzi od presjeka
			Duz *nova_duz1 = new Duz(tacka, trenutna->B);
			Duz *nova_duz2 = new Duz(tacka, druga->B);

			// Dodaj nove segmente u status
			auto it_ispod = status.insert({nova_duz1, polIndex}).first;
			auto it_iznad = status.insert({nova_duz2, polIndex2}).first;

			// Provjeri presjeke novih duzi
			auto it_prije = it_iznad;
			if (it_iznad != status.begin()) {
				it_prije--;
				processIntersection(it_prije->first, it_iznad->first, tacka.x, eventQueue, it_prije->second, it_iznad->second);
			}

			auto it_poslije = it_ispod;
			if (it_poslije != --status.end()) {
				it_poslije++;
				processIntersection(it_ispod->first, it_poslije->first, tacka.x, eventQueue, it_ispod->second, it_poslije->second);
			}

			// Dodajemo nova dogadjaje
			eventQueue.push({nova_duz1->B, {nova_duz1, nullptr}, {polIndex, -1}});
			eventQueue.push({nova_duz2->B, {nova_duz2, nullptr}, {polIndex2, -1}});
		}
	}

	// Prikaz svih presjeka u žutoj boji
	for (auto& pt : intersectionPoints) {
		pt.Crtaj(Slika, clYellow);
	}
}

// Spora verzija za provjeru presjeka između svih duzi
void __fastcall TForm1::CheckIntersectionsSporo() {
	vector<Duz> edges;

	// Biljezimo sve duzi iz svih poligona
    for (const auto& polygon : poligoni) {
        for (size_t j = 0; j < polygon.size(); ++j) {
            Tacka a = polygon[j];
            Tacka b = polygon[(j + 1) % polygon.size()];
            edges.push_back(Duz(a, b));  // Dodaj duz u listu
        }
    }

    // Provjeri presjeke svih parova duzi
	for (size_t i = 0; i < edges.size(); ++i) {
        for (size_t j = i + 1; j < edges.size(); ++j) {
			// Preskoči duzi koji dijele zajednički vrh
            if (edges[i].A.x == edges[j].A.x && edges[i].A.y == edges[j].A.y ||
                edges[i].A.x == edges[j].B.x && edges[i].A.y == edges[j].B.y ||
                edges[i].B.x == edges[j].A.x && edges[i].B.y == edges[j].A.y ||
                edges[i].B.x == edges[j].B.x && edges[i].B.y == edges[j].B.y) {
                continue;
            }

            // Provjeri presjek duzi ako ne dijele vrhove
            if (daLiSeDuziSijeku(edges[i], edges[j])) {
                intersectionPoints.push_back(presjekPravih(edges[i], edges[j]));
            }
        }
	}

	// Prikaz svih presjeka
	for (auto& pt : intersectionPoints) {
		pt.Crtaj(Slika, clYellow);  //
    }
}


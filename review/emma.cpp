#using <mscorlib.dll>
#using <System.dll>
#include "pch.h"

using namespace System;
using namespace System::Collections::Generic;

ref class Kante {
public:
    String^ ziel;
    int gewicht;

    Kante(String^ z, int g) {
        ziel = z;
        gewicht = g;
    }
};

ref class Graph {
private:
    Dictionary<String^, List<Kante^>^>^ daten;

public:
    Graph() {
        daten = gcnew Dictionary<String^, List<Kante^>^>();
    }

    void knotenHinzufuegen(String^ name) {
        if (!daten->ContainsKey(name)) {
            daten->Add(name, gcnew List<Kante^>());
        }
    }

    void kanteHinzufuegen(String^ start, String^ ziel, int gewicht) {
        knotenHinzufuegen(start);
        knotenHinzufuegen(ziel);

        daten[start]->Add(gcnew Kante(ziel, gewicht));
        daten[ziel]->Add(gcnew Kante(start, gewicht));
    }

    bool knotenVorhanden(String^ name) {
        return daten->ContainsKey(name);
    }

    void kuerzesteWegeBerechnen(String^ startKnoten) {
        Dictionary<String^, int>^ entfernung = gcnew Dictionary<String^, int>();
        Dictionary<String^, String^>^ vorgaenger = gcnew Dictionary<String^, String^>();
        List<String^>^ unbesucht = gcnew List<String^>();

        for each (KeyValuePair<String^, List<Kante^>^> eintrag in daten) {
            entfernung->Add(eintrag.Key, Int32::MaxValue);
            vorgaenger->Add(eintrag.Key, nullptr);
            unbesucht->Add(eintrag.Key);
        }

        entfernung[startKnoten] = 0;

        while (unbesucht->Count > 0) {
            String^ aktuellerKnoten = nullptr;
            int kleinsteEntfernung = Int32::MaxValue;

            for each (String ^ name in unbesucht) {
                if (entfernung[name] < kleinsteEntfernung) {
                    kleinsteEntfernung = entfernung[name];
                    aktuellerKnoten = name;
                }
            }

            if (aktuellerKnoten == nullptr) {
                break;
            }

            unbesucht->Remove(aktuellerKnoten);

            for each (Kante ^ k in daten[aktuellerKnoten]) {
                if (unbesucht->Contains(k->ziel)) {
                    int neueEntfernung = entfernung[aktuellerKnoten] + k->gewicht;

                    if (neueEntfernung < entfernung[k->ziel]) {
                        entfernung[k->ziel] = neueEntfernung;
                        vorgaenger[k->ziel] = aktuellerKnoten;
                    }
                }
            }
        }

        Console::WriteLine();
        Console::WriteLine("Kuerzeste Wege von Startknoten {0}:", startKnoten);
        Console::WriteLine();

        List<String^>^ namen = gcnew List<String^>();
        for each (KeyValuePair<String^, List<Kante^>^> eintrag in daten) {
            namen->Add(eintrag.Key);
        }
        namen->Sort();

        for each (String ^ ziel in namen) {
            if (entfernung[ziel] == Int32::MaxValue) {
                Console::WriteLine("Ziel {0}: nicht erreichbar", ziel);
            }
            else {
                Console::Write("Ziel {0}: {1} Minuten", ziel, entfernung[ziel]);

                if (ziel != startKnoten) {
                    List<String^>^ weg = gcnew List<String^>();
                    String^ aktuell = ziel;

                    while (aktuell != nullptr) {
                        weg->Insert(0, aktuell);
                        aktuell = vorgaenger[aktuell];
                    }

                    Console::Write("  Weg: ");
                    for (int i = 0; i < weg->Count; i++) {
                        Console::Write(weg[i]);
                        if (i < weg->Count - 1) {
                            Console::Write(" -> ");
                        }
                    }
                }

                Console::WriteLine();
            }
        }
    }
};

int main(array<String^>^ args)
{
    Graph^ graph = gcnew Graph();

    graph->kanteHinzufuegen("A", "B", 4);
    graph->kanteHinzufuegen("A", "C", 2);
    graph->kanteHinzufuegen("B", "C", 1);
    graph->kanteHinzufuegen("B", "D", 5);
    graph->kanteHinzufuegen("C", "D", 8);
    graph->kanteHinzufuegen("C", "E", 10);
    graph->kanteHinzufuegen("D", "E", 2);
    graph->kanteHinzufuegen("D", "F", 6);
    graph->kanteHinzufuegen("E", "F", 3);

    Console::WriteLine("Campus-Routing mit Dijkstra");
    Console::WriteLine("Verfuegbare Gebaeude: A, B, C, D, E, F");
    Console::WriteLine("Bitte Startknoten eingeben:");

    String^ start = Console::ReadLine();
    start = start->Trim()->ToUpper();

    if (!graph->knotenVorhanden(start)) {
        Console::WriteLine("Dieser Knoten ist nicht vorhanden.");
        return 0;
    }

    graph->kuerzesteWegeBerechnen(start);

    Console::WriteLine();
    Console::WriteLine("Programm beendet");
    Console::ReadLine();

    return 0;
}

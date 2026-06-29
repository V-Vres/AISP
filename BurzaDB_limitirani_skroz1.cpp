#include <iostream>
#include <fstream>
#include <sstream>
#include <map>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <queue>
#include <chrono>
#include <algorithm>
#include <limits>
using namespace std;


const int MAX_ISPIS = 100;


struct StockEntry {
    double open;
    double high;
    double low;
    double close;
    double volume;
    double dividends;
    double stockSplits;
};

class BurzaDB {
private:
    
    map<string, map<string, StockEntry>> byTicker;

    
    map<string, map<string, StockEntry>> byDate;

    
    unordered_map<string, double> ukupniVolumen;
    unordered_map<string, double> ukupneDividende;

    
    template<typename Func>
    double izmjeriVrijeme(Func f) {
        auto pocetak = chrono::high_resolution_clock::now();
        f();
        auto kraj = chrono::high_resolution_clock::now();
        return chrono::duration_cast<chrono::microseconds>(kraj - pocetak).count() / 1000.0;
    }

   
    void ucitajRedak(const string& redak) {
        try {
            stringstream ss(redak);
            string datum, ticker, field;
            double open, high, low, close, volume, dividends, splits;

            getline(ss, datum, ',');
            getline(ss, ticker, ',');

            if (datum.empty() || ticker.empty()) return;

            getline(ss, field, ','); open      = field.empty() ? 0.0 : stod(field);
            getline(ss, field, ','); high      = field.empty() ? 0.0 : stod(field);
            getline(ss, field, ','); low       = field.empty() ? 0.0 : stod(field);
            getline(ss, field, ','); close     = field.empty() ? 0.0 : stod(field);
            getline(ss, field, ','); volume    = field.empty() ? 0.0 : stod(field);
            getline(ss, field, ','); dividends = field.empty() ? 0.0 : stod(field);
            getline(ss, field, ','); splits    = field.empty() ? 0.0 : stod(field);

            StockEntry entry = {open, high, low, close, volume, dividends, splits};

            byTicker[ticker][datum] = entry;
            byDate[datum][ticker] = entry;
            ukupniVolumen[ticker] += volume;
            ukupneDividende[ticker] += dividends;
        } catch (...) {
            cerr << "Greska pri parsiranju retka: " << redak << "\n";
        }
    }

public:
    
    void ucitajDatoteku(const string& naziv) {
        ifstream datoteka(naziv);
        if (!datoteka.is_open()) {
            cerr << "Greska: Ne mogu otvoriti datoteku " << naziv << "\n";
            return;
        }
        string redak;
        getline(datoteka, redak);
        while (getline(datoteka, redak)) {
            if (!redak.empty())
                ucitajRedak(redak);
        }
        datoteka.close();
        cout << "Datoteka ucitana uspjesno.\n\n";
    }

    // Upit 1: Dohvati sve dionice za odredeni datum
    void sveZaDatum(const string& datum) {
        map<string, StockEntry>* podaci = nullptr;
        auto t = izmjeriVrijeme([&]() {
            auto it = byDate.find(datum);
            if (it != byDate.end())
                podaci = &it->second;
        });
        if (podaci == nullptr) {
            cout << "Nema podataka za datum " << datum << "\n";
        } else {
            cout << "Dionice na " << datum << " (ukupno " << podaci->size()
                 << ", prikazujem max " << MAX_ISPIS << "):\n";
            int i = 0;
            for (auto& par : *podaci) {
                if (i >= MAX_ISPIS) break;
                cout << "  " << par.first
                     << " | Close: " << par.second.close
                     << " | Vol: " << par.second.volume << "\n";
                i++;
            }
        }
        cout << "[Upit 1] Vrijeme: " << t << " ms\n\n";
    }

    // Upit 2: Prosjecna zavrsna cijena za odredenu dionicu
    double prosjecnaCijena(const string& ticker) {
        double avg = 0.0;
        auto t = izmjeriVrijeme([&]() {
            auto it = byTicker.find(ticker);
            if (it == byTicker.end()) {
                cout << "Ticker " << ticker << " ne postoji.\n";
                return;
            }
            double zbroj = 0.0;
            for (auto& par : it->second)
                zbroj += par.second.close;
            avg = zbroj / it->second.size();
        });
        cout << "[Upit 2] Prosjecna cijena " << ticker << ": " << avg << "\n";
        cout << "Vrijeme: " << t << " ms\n\n";
        return avg;
    }

    // Upit 3: Najvisja cijena dionice u zadanom vremenskom rasponu
    double najvisaCijenaURasponu(const string& ticker, const string& od, const string& do_) {
        double max_cijena = -1.0;
        auto t = izmjeriVrijeme([&]() {
            auto it = byTicker.find(ticker);
            if (it == byTicker.end()) return;

            
            auto pocetak = it->second.lower_bound(od);
            auto kraj = it->second.upper_bound(do_);

            for (auto i = pocetak; i != kraj; ++i)
                max_cijena = max(max_cijena, i->second.high);
        });
        cout << "[Upit 3] Najvisa cijena " << ticker << " (" << od << " - " << do_ << "): " << max_cijena << "\n";
        cout << "Vrijeme: " << t << " ms\n\n";
        return max_cijena;
    }

    // Upit 4: Prikazi sve jedinstvene tickere
    void sviJedinstveniTickeri() {
        size_t ukupno = 0;
        auto t = izmjeriVrijeme([&]() {
            ukupno = byTicker.size();
        });
        cout << "Jedinstveni tickeri (ukupno " << ukupno
             << ", prikazujem max " << MAX_ISPIS << "):\n";
        int i = 0;
        for (auto& par : byTicker) {
            if (i >= MAX_ISPIS) break;
            cout << "  " << par.first << "\n";
            i++;
        }
        cout << "[Upit 4] Vrijeme: " << t << " ms\n\n";
    }

    // Upit 5: Provjeri postoji li ticker
    bool postojiTicker(const string& ticker) {
        bool postoji = false;
        auto t = izmjeriVrijeme([&]() {
            postoji = byTicker.count(ticker) > 0;
        });
        cout << "[Upit 5] Ticker " << ticker << ": " << (postoji ? "postoji" : "ne postoji") << "\n";
        cout << "Vrijeme: " << t << " ms\n\n";
        return postoji;
    }

    // Upit 6: Broj datuma kada je barem jedna dionica imala close iznad praga
    int datumiBarem1IznadPraga(double prag) {
        int broj = 0;
        auto t = izmjeriVrijeme([&]() {
            for (auto& datumPar : byDate) {
                for (auto& tickerPar : datumPar.second) {
                    if (tickerPar.second.close > prag) {
                        broj++;
                        break;
                    }
                }
            }
        });
        cout << "[Upit 6] Datumi s barem jednom dionicom iznad " << prag << ": " << broj << "\n";
        cout << "Vrijeme: " << t << " ms\n\n";
        return broj;
    }

    // Upit 7: Zavrsna cijena za tocno odredenu dionicu i datum
    double cijenaZatvaranja(const string& ticker, const string& datum) {
        double cijena = -1.0;
        auto t = izmjeriVrijeme([&]() {
            auto it = byTicker.find(ticker);
            if (it != byTicker.end()) {
                auto jt = it->second.find(datum);
                if (jt != it->second.end())
                    cijena = jt->second.close;
            }
        });
        cout << "[Upit 7] Cijena zatvaranja " << ticker << " na " << datum << ": " << cijena << "\n";
        cout << "Vrijeme: " << t << " ms\n\n";
        return cijena;
    }

    // Upit 8: Svi datumi i cijene zatvaranja za dionicu
    void sviDatumiICijene(const string& ticker) {
        map<string, StockEntry>* podaci = nullptr;
        auto t = izmjeriVrijeme([&]() {
            auto it = byTicker.find(ticker);
            if (it != byTicker.end())
                podaci = &it->second;
        });
        if (podaci == nullptr) {
            cout << "Ticker " << ticker << " ne postoji.\n";
        } else {
            cout << "Datumi i cijene za " << ticker << " (ukupno " << podaci->size()
                 << ", prikazujem max " << MAX_ISPIS << "):\n";
            int i = 0;
            for (auto& par : *podaci) {
                if (i >= MAX_ISPIS) break;
                cout << "  " << par.first << ": " << par.second.close << "\n";
                i++;
            }
        }
        cout << "[Upit 8] Vrijeme: " << t << " ms\n\n";
    }

    // Upit 9: Ukupni volumen za dionicu
    double ukupniVolumenTicker(const string& ticker) {
        double vol = 0.0;
        auto t = izmjeriVrijeme([&]() {
            auto it = ukupniVolumen.find(ticker);
            if (it != ukupniVolumen.end())
                vol = it->second;
        });
        cout << "[Upit 9] Ukupni volumen " << ticker << ": " << vol << "\n";
        cout << "Vrijeme: " << t << " ms\n\n";
        return vol;
    }

    // Upit 10: Provjeri postoje li podaci za ticker i datum
    bool postojePodaci(const string& ticker, const string& datum) {
        bool postoji = false;
        auto t = izmjeriVrijeme([&]() {
            auto it = byTicker.find(ticker);
            if (it != byTicker.end())
                postoji = it->second.count(datum) > 0;
        });
        cout << "[Upit 10] Podaci za " << ticker << " na " << datum << ": " << (postoji ? "Da" : "Ne") << "\n";
        cout << "Vrijeme: " << t << " ms\n\n";
        return postoji;
    }

    // Upit 11: Otvaranje i zatvaranje u konstantnom vremenu O(log n)
    pair<double, double> otvaranjeIZatvaranje(const string& ticker, const string& datum) {
        pair<double, double> rezultat = {-1.0, -1.0};
        auto t = izmjeriVrijeme([&]() {
            auto it = byTicker.find(ticker);
            if (it != byTicker.end()) {
                auto jt = it->second.find(datum);
                if (jt != it->second.end())
                    rezultat = {jt->second.open, jt->second.close};
            }
        });
        cout << "[Upit 11] " << ticker << " na " << datum
             << " | Open: " << rezultat.first << " | Close: " << rezultat.second << "\n";
        cout << "Vrijeme: " << t << " ms\n\n";
        return rezultat;
    }

    // Upit 12: Iznos dividendi za dionicu na datum
    double dividende(const string& ticker, const string& datum) {
        double div = -1.0;
        auto t = izmjeriVrijeme([&]() {
            auto it = byTicker.find(ticker);
            if (it != byTicker.end()) {
                auto jt = it->second.find(datum);
                if (jt != it->second.end())
                    div = jt->second.dividends;
            }
        });
        cout << "[Upit 12] Dividende " << ticker << " na " << datum << ": " << div << "\n";
        cout << "Vrijeme: " << t << " ms\n\n";
        return div;
    }

    // Upit 13: Top 10 dionica po volumenu na odredeni datum
    vector<pair<string, double>> top10PoVolumenu(const string& datum) {
        vector<pair<string, double>> rezultat;
        auto t = izmjeriVrijeme([&]() {
            auto it = byDate.find(datum);
            if (it == byDate.end()) return;

            
            priority_queue<pair<double, string>,
                           vector<pair<double, string>>,
                           greater<pair<double, string>>> minHeap;

            for (auto& par : it->second) {
                minHeap.push({par.second.volume, par.first});
                if (minHeap.size() > 10)
                    minHeap.pop();
            }

            while (!minHeap.empty()) {
                rezultat.push_back({minHeap.top().second, minHeap.top().first});
                minHeap.pop();
            }
            reverse(rezultat.begin(), rezultat.end());
        });
        cout << "[Upit 13] Top 10 po volumenu na " << datum << ":\n";
        for (auto& p : rezultat)
            cout << "  " << p.first << ": " << p.second << "\n";
        cout << "Vrijeme: " << t << " ms\n\n";
        return rezultat;
    }

    // Upit 14: 5 dionica s najnizim cijenama zatvaranja
    vector<pair<string, double>> najnizih5Cijena() {
        vector<pair<string, double>> rezultat;
        auto t = izmjeriVrijeme([&]() {
            
            priority_queue<pair<double, string>> maxHeap;

            for (auto& tickerPar : byTicker) {
                double min_cijena = numeric_limits<double>::max();
                for (auto& datumPar : tickerPar.second)
                    min_cijena = min(min_cijena, datumPar.second.close);

                maxHeap.push({min_cijena, tickerPar.first});
                if (maxHeap.size() > 5)
                    maxHeap.pop();
            }

            while (!maxHeap.empty()) {
                rezultat.push_back({maxHeap.top().second, maxHeap.top().first});
                maxHeap.pop();
            }
            reverse(rezultat.begin(), rezultat.end());
        });
        cout << "[Upit 14] 5 dionica s najnizim cijenama:\n";
        for (auto& p : rezultat)
            cout << "  " << p.first << ": " << p.second << "\n";
        cout << "Vrijeme: " << t << " ms\n\n";
        return rezultat;
    }

    // Upit 15: Top 5 dionica s najvecim ukupnim dividendama
    vector<pair<string, double>> top5Dividendi() {
        vector<pair<string, double>> rezultat;
        auto t = izmjeriVrijeme([&]() {
            priority_queue<pair<double, string>,
                           vector<pair<double, string>>,
                           greater<pair<double, string>>> minHeap;

            for (auto& par : ukupneDividende) {
                minHeap.push({par.second, par.first});
                if (minHeap.size() > 5)
                    minHeap.pop();
            }

            while (!minHeap.empty()) {
                rezultat.push_back({minHeap.top().second, minHeap.top().first});
                minHeap.pop();
            }
            reverse(rezultat.begin(), rezultat.end());
        });
        cout << "[Upit 15] Top 5 po dividendama:\n";
        for (auto& p : rezultat)
            cout << "  " << p.first << ": " << p.second << "\n";
        cout << "Vrijeme: " << t << " ms\n\n";
        return rezultat;
    }

    // Upit 16a: Dodavanje novog zapisa
    void dodajZapis(const string& ticker, const string& datum,
                    double open, double high, double low, double close,
                    double volume, double dividends, double splits) {
        auto t = izmjeriVrijeme([&]() {
            StockEntry entry = {open, high, low, close, volume, dividends, splits};

            
            if (byTicker.count(ticker) && byTicker[ticker].count(datum)) {
                StockEntry& stari = byTicker[ticker][datum];
                ukupniVolumen[ticker] -= stari.volume;
                ukupneDividende[ticker] -= stari.dividends;
            }

            byTicker[ticker][datum] = entry;
            byDate[datum][ticker] = entry;
            ukupniVolumen[ticker] += volume;
            ukupneDividende[ticker] += dividends;
        });
        cout << "[Upit 16] Dodan zapis: " << ticker << " na " << datum << "\n";
        cout << "Vrijeme: " << t << " ms\n\n";
    }

    // Upit 16b: Brisanje zapisa za tocno odredenu dionicu i datum
    void obrisiZapis(const string& ticker, const string& datum) {
        auto t = izmjeriVrijeme([&]() {
            auto it = byTicker.find(ticker);
            if (it == byTicker.end()) {
                cout << "Ticker " << ticker << " ne postoji.\n";
                return;
            }
            auto jt = it->second.find(datum);
            if (jt == it->second.end()) {
                cout << "Nema zapisa za " << ticker << " na " << datum << ".\n";
                return;
            }

            
            ukupniVolumen[ticker] -= jt->second.volume;
            ukupneDividende[ticker] -= jt->second.dividends;

            
            it->second.erase(jt);
            byDate[datum].erase(ticker);

            
            if (it->second.empty()) {
                byTicker.erase(it);
                ukupniVolumen.erase(ticker);
                ukupneDividende.erase(ticker);
            }
            if (byDate[datum].empty())
                byDate.erase(datum);

            cout << "Obrisan zapis: " << ticker << " na " << datum << "\n";
        });
        cout << "Vrijeme: " << t << " ms\n\n";
    }

    // Upit 16c: Brisanje svih zapisa za odredeni ticker
    void obrisiTicker(const string& ticker) {
        auto t = izmjeriVrijeme([&]() {
            auto it = byTicker.find(ticker);
            if (it == byTicker.end()) {
                cout << "Ticker " << ticker << " ne postoji.\n";
                return;
            }

            
            for (auto& datumPar : it->second) {
                byDate[datumPar.first].erase(ticker);
                if (byDate[datumPar.first].empty())
                    byDate.erase(datumPar.first);
            }

            byTicker.erase(it);
            ukupniVolumen.erase(ticker);
            ukupneDividende.erase(ticker);

            cout << "Obrisan ticker: " << ticker << "\n";
        });
        cout << "Vrijeme: " << t << " ms\n\n";
    }
};

int main() {
    BurzaDB db;
    db.ucitajDatoteku("C:\\Users\\codwt\\Desktop\\Algoritmi i strukture podataka\\data_mali2.csv");

    // Upit 1
    db.sveZaDatum("1962-01-02");

    // Upit 2
    db.prosjecnaCijena("IBM");

    // Upit 3
    db.najvisaCijenaURasponu("IBM", "1962-01-02", "1970-01-01");

    // Upit 4
    db.sviJedinstveniTickeri();

    // Upit 5
    db.postojiTicker("IBM");
    db.postojiTicker("XYZ");

    // Upit 6
    db.datumiBarem1IznadPraga(500.0);

    // Upit 7
    db.cijenaZatvaranja("IBM", "1962-01-02");

    // Upit 8
    db.sviDatumiICijene("IBM");

    // Upit 9
    db.ukupniVolumenTicker("IBM");

    // Upit 10
    db.postojePodaci("IBM", "1962-01-02");
    db.postojePodaci("IBM", "2099-01-01");

    // Upit 11
    db.otvaranjeIZatvaranje("IBM", "1962-01-02");

    // Upit 12
    db.dividende("IBM", "1962-01-02");

    // Upit 13
    db.top10PoVolumenu("1962-01-02");

    // Upit 14
    db.najnizih5Cijena();

    // Upit 15
    db.top5Dividendi();

    // Upit 16 - dodavanje
    db.dodajZapis("NOVO", "2025-01-01", 50.0, 55.0, 48.0, 53.0, 20000.0, 1.5, 0.0);
    db.postojiTicker("NOVO"); // provjera da je dodan

    // Upit 16 - brisanje jednog zapisa
    db.obrisiZapis("NOVO", "2025-01-01");
    db.postojiTicker("NOVO"); // provjera da je obrisan

    // Upit 16 - brisanje cijelog tickera
    db.dodajZapis("PRIVREMENI", "2025-06-01", 10.0, 12.0, 9.0, 11.0, 5000.0, 0.5, 0.0);
    db.obrisiTicker("PRIVREMENI");
    db.postojiTicker("PRIVREMENI");

    return 0;
}

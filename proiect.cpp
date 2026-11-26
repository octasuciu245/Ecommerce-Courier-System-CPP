    #include <iostream>
#include <string>
#include <vector>
#include <map>
#include <stdexcept>
using namespace std;

class Produs {
private:
    int id;
    string nume;
    float pret;
    int cantitate_stoc;
public:
    Produs(int id = 0, const string& nume = "Nimic", float pret = 0.0, int cantitate_stoc = 0);
    Produs(const Produs& p);
    virtual ~Produs() {
        //cout<<"S-a distrus produsul"<<endl;
    }

    Produs& operator= (const Produs& p);
    virtual void afisare(ostream& out) const {
        out << "Produs(ID: "<<id<<"; Nume: "<<nume<<"; Pret: "<<pret<<"; Stoc: "<<cantitate_stoc<<")\n";
    }

    friend ostream& operator<<(ostream& out, const Produs& p);
    friend istream& operator>>(istream&, Produs& p);

    void operator+= (int cantitate_noua);
    friend bool operator< (const Produs& p1, const Produs& p2);//preferam friend deoarece avem un operator binar(p1<p2)

    // friend class Comanda;
    float getPret() const{
        return pret;
    }

    void scade_stoc(){this->cantitate_stoc--;}

    bool esteInStoc() const{
        return this->cantitate_stoc > 0;
    }

    virtual int luni_garantie() const=0;

};

Produs::Produs(const int id, const string& nume, float pret, int cantitate_stoc) :id(id), nume(nume), pret(pret), cantitate_stoc(cantitate_stoc)
{
    cout<<"S-a creat produsul cu numele: "<<nume<<" "<<"si id-ul: "<<id<<endl;
}

Produs::Produs(const Produs& p) :id(p.id), nume(p.nume), pret(p.pret), cantitate_stoc(p.cantitate_stoc)
{
    cout<<"Constructor copiere"<<endl;
}

Produs& Produs::operator= (const Produs& p) {
    if (this == &p) return *this;
    this->id = p.id;
    this->nume = p.nume;
    this->pret = p.pret;
    this->cantitate_stoc = p.cantitate_stoc;
    return *this; //ca sa nu returnam o copie, ci fix obiectul
}

ostream& operator<<(ostream& out, const Produs& p) {
    p.afisare(out);
    return out;
}

istream& operator>>(istream& in, Produs& p) {
    cout << "Introduceti ID-ul: ";
    in >> p.id;
    cout << "Introduceti numele: ";
    in >> p.nume;
    cout << "Introduceti pretul: ";
    in >> p.pret;
    cout << "Introduceti cantitatea din stoc: ";
    in >> p.cantitate_stoc;
    return in;
}

void Produs::operator+= (int cantitate_noua) {
    this->cantitate_stoc += cantitate_noua;
}

bool operator< (const Produs& p1, const Produs& p2) {
    return p1.pret < p2.pret;
}


enum class StareComanda {
    IN_ASTEPTARE,
    IN_DEPOZIT,
    EXPEDIATA,
    LIVRATA
};


class Comanda {
protected:
    vector<Produs*> produse;
    int numar_awb;
    float discount;
    StareComanda stare;
    inline static float prag_livrare = 500.0;
    inline static float taxa_livrare = 15.0;
public:
    Comanda(const vector<Produs*>& produse={}, int numar_awb = 0, float discount=0.0);
    virtual ~Comanda() {
        for (Produs* p : produse)
            delete p;
    };
    void adaugare_produs(Produs& p);
    virtual void afisare_comanda();
    float pret_total() const;
    static float aplica_politica_livrare(float suma);
    bool validare_cod(const string& cod_tastatura);

    void set_stare(StareComanda stare_noua) {
        if (this->stare == StareComanda::LIVRATA) {
            throw runtime_error("O comanda livrata nu mai poate fi modificata!");
        }
        this->stare = stare_noua;
    }

    string get_stare_text() const {
        switch (stare) {
            case StareComanda::IN_ASTEPTARE: return "In Asteptare";
            case StareComanda::IN_DEPOZIT:   return "In Depozit";
            case StareComanda::EXPEDIATA:    return "Expediata";
            case StareComanda::LIVRATA:     return "Livrata";
            default: return "Necunoscuta";
        }
    }

    int get_numar_awb() const {
        return this->numar_awb;
    }

    Comanda(const Comanda& c);
    Comanda& operator=(const Comanda& c);

    void restabileste_stoc() {
        for (Produs* p : produse) {
            *p += 1;
        }
    }
};

Comanda::Comanda(const vector<Produs*>& produse, int numar_awb, float discount) :produse{produse}, numar_awb(numar_awb), discount(discount), stare(StareComanda::IN_ASTEPTARE){
    cout<<"S-a creat comanda: "<<numar_awb<<endl;
}

Comanda::Comanda(const Comanda &c) :produse(c.produse), numar_awb(c.numar_awb) , discount(c.discount) , stare(c.stare){
    cout << "Constructor copiere Comanda apelat pentru AWB: " << numar_awb << endl;
}

Comanda& Comanda::operator=(const Comanda& c) {
    if (this == &c) return *this;
    this->produse = c.produse;
    this->numar_awb = c.numar_awb;
    this->discount = c.discount;
    this->stare = c.stare;
    return *this;
}

void Comanda::adaugare_produs(Produs& p) {
if (p.esteInStoc()) {
    p.scade_stoc();
    produse.push_back(&p);
    cout<<"Produsul a fost adaugat cu succes"<<endl;
}
else cout<<"Produsul nu mai este pe stoc, deci nu poate fi adaugat la comanda."<<endl;
}

void Comanda::afisare_comanda() {
    cout << "\n=== Comanda AWB: " << numar_awb << " ===\n";
    cout << "Status: [" << get_stare_text() << "]\n";
    cout << "Produse continute:\n";

    if (produse.empty()) {
        cout << "  (Niciun produs adaugat)\n";
    } else {
        for (const Produs* i : produse) {
            cout << "  - " << *i;
        }
    }
}

bool Comanda::validare_cod(const string& cod_tastatura) {
    if (cod_tastatura=="Octa10") {
        discount=0.1;
        cout<<"Cod valid, se va aplica 10% reducere\n"<<endl;
        return true;
    }
    else if (cod_tastatura=="Student15") {
            discount=0.15;
            cout<<"Cod valid, se va aplica 15% reducere\n"<<endl;
            return true;
        }
    else if (cod_tastatura=="Info20") {
            discount=0.2;
            cout<<"Cod valid, se va aplica 20% reducere\n"<<endl;
            return true;
        }
    else {
        cout<<"Cod invalid.\n"<<endl;
        return false;
    }
}

float Comanda::aplica_politica_livrare(float suma) {
    if (suma==0) {
        cout<<"Cosul dumneavoastra este gol, pretul comenzii este 0."<<endl;
        return 0.0;
    }

    if (suma>= prag_livrare) {
        cout << "-> Cost livrare: 0 RON (Comanda depasetste pragul de " << prag_livrare<< " RON!).\n";
        return 0.0;
    } else {
        cout << "-> Cost livrare: " << taxa_livrare<< " RON. ";
        return taxa_livrare;
    }
}

float Comanda::pret_total() const{
    float suma = 0;
    for (const Produs* i : produse)
        suma = suma + i->getPret();
    if (discount!=0.0)
        suma=suma - suma * discount;

    float total = suma + Comanda::aplica_politica_livrare(suma);
    cout << "TOTAL DE PLATA: " << total<< " RON\n";
    return total;
}


class ComandaFirma : public Comanda {
private:
    string cui;
    string nume_companie;
public:
    ComandaFirma(const vector<Produs*>& produse={}, int numar_awb = 0, float discount=0.0, const string& cui="0000", const string& nume_companie="Nimic");

    void afisare_comanda() override {
        Comanda::afisare_comanda();
        cout << "Detalii Firma -> Nume: " << nume_companie << " | CUI: " << cui << "\n";
        cout << "===========================\n";
    }
    ComandaFirma(const ComandaFirma& c);
    ComandaFirma& operator=(const ComandaFirma& c);
};

ComandaFirma::ComandaFirma(const vector<Produs*>& produse, int numar_awb, float discount, const string& cui, const string& nume_companie)
    :Comanda(produse, numar_awb, discount), cui(cui), nume_companie(nume_companie) {
    cout<< "O noua comanda cu awb-ul "<< this->numar_awb << " a fost inregistrata cu succes.\n";
}

ComandaFirma::ComandaFirma(const ComandaFirma& c)
    : Comanda(c), cui(c.cui), nume_companie(c.nume_companie) {
    cout << "Constructor copiere ComandaFirma apelat.\n";
}

ComandaFirma& ComandaFirma::operator=(const ComandaFirma& c) {
    if (this == &c) return *this;
    Comanda::operator=(c);
    this->cui = c.cui;
    this->nume_companie = c.nume_companie;
    return *this;
}




class ComandaInternationala : public Comanda {
private:
    string tara;
    string moneda;
public:
    ComandaInternationala(const vector<Produs*>& produse={}, int numar_awb = 0, float discount=0.0,
        const string& tara="Nimic", const string& moneda="Nimic");

    ComandaInternationala(const ComandaInternationala& c);
    ComandaInternationala& operator=(const ComandaInternationala& c);

    string get_tara() const {
        return this->tara;
    }

    void afisare_comanda() override {
        Comanda::afisare_comanda();
        cout << "Detalii Vamale -> Tara: " << tara << " | Moneda: " << moneda << ".\n";
        cout << "===========================\n";
    }

};

ComandaInternationala::ComandaInternationala(const vector<Produs*>& produse, int numar_awb, float discount,
     const string &tara, const string &moneda)
        :Comanda(produse, numar_awb, discount), tara(tara), moneda(moneda)
{
    cout<< "O noua comanda cu awb-ul "<<this->numar_awb<< " a fost inregistrata in tara "<<this->tara<<" .\n";
}

ComandaInternationala::ComandaInternationala(const ComandaInternationala& c): Comanda(c), tara(c.tara), moneda(c.moneda) {
    cout << "Constructor copiere ComandaInternationala apelat.\n";
}

ComandaInternationala& ComandaInternationala::operator=(const ComandaInternationala& c) {
    if (this == &c) return *this;
    Comanda::operator=(c);
    this->tara = c.tara;
    this->moneda = c.moneda;
    return *this;
}



class Curier {
private:
    string nume;
    vector<Comanda*> comenzi;
    static Curier* instance;
    Curier(){nume = "SameDay";}
public:
    Curier(const Curier& c) = delete;
    Curier& operator=(const Curier& c) = delete;
    ~Curier() {
        for (Comanda* c : comenzi) {
            delete c;
        }
    }

    static Curier* getInstance() {
        if (!instance)
            instance = new Curier;
        return instance;
    }

    static void distruge_instanta() {
        if (instance != nullptr) {
            delete instance;
            instance = nullptr;
        }
    }
    void afisare_comenzi() const;
    void adaugare_comanda(Comanda* c);

    void afisare_raport_vamal() const;

    void actualizeaza_stare_comanda(int awb, StareComanda stare_noua) const;
};

Curier* Curier::instance=0;

void Curier::adaugare_comanda(Comanda* c) {comenzi.push_back(c);}

void Curier::afisare_comenzi() const{
    if (comenzi.empty()) {
        cout << "Nu exista nicio comanda inregistrata in sistemul curierului.\n";
        return;
    }
    cout<<"Comenzile curierului: \n";
    for (Comanda* c : comenzi) {
        c->afisare_comanda();
    }
}

void Curier::afisare_raport_vamal() const{
    map<string, int> tari;
    for (Comanda* c : comenzi) {
        ComandaInternationala* com_int = dynamic_cast<ComandaInternationala*>(c);

        if (com_int != nullptr) {
            string tara = com_int->get_tara();
            tari[tara]++;
        }
    }

    if (tari.empty()) cout<<"Nu exista livrari in alte tari.\n";
    else {
        for (const auto& [tara, numar_colete] : tari)
            cout<<"-> "<< tara << ": "<< numar_colete<<endl;
    }
}

void Curier::actualizeaza_stare_comanda(int awb, StareComanda stare_noua) const{
    for (auto* c : comenzi) {
        if (c->get_numar_awb() == awb) {
            c->set_stare(stare_noua);
            cout << "Succes: Starea comenzii " << awb << " a fost actualizata.\n";
            return;
        }
    }
    // Daca ajungem aici, inseamna ca nu am gasit-o
    throw runtime_error("Comanda cu AWB-ul specificat nu exista.");
}



class Ceas : public Produs {
protected:
    string firma;
    string material_curea;
    int an_fabricatie;
public:
    Ceas(int id=0, const string& nume="Nimic", float pret=0.0, int cantitate_stoc=0, const string& firma="Nimic",
        const string& material_curea="Nimic", int an_fabricatie=0); //am dat valori de rezerva ca sa putem scrie Ceas c1;(fara parametri), am psu si la variabilele mostenite deoarece construcotrul acelei clase nu apuca sa fie apelat daca nu dam exact cati parametrii am promis

    int luni_garantie() const override{ return 24;}

    Ceas(const Ceas& c);
    Ceas& operator=(const Ceas& c);

    void afisare(ostream& out) const override {
        out << "[CEAS] ";
        Produs::afisare(out);
        out << " -> Detalii: Firma " << firma << ", Curea " << material_curea << ", An " << an_fabricatie<<"\n";
    }

};

Ceas::Ceas(int id, const string& nume, float pret, int cantitate_stoc, const string& firma, const string& material_curea, const int an_fabricatie)
: Produs(id, nume, pret, cantitate_stoc),  firma(firma), material_curea(material_curea), an_fabricatie(an_fabricatie) {
    cout << "Un nou Ceas marca " << this->firma << " a fost adaugat in depozit.\n";
}

Ceas::Ceas(const Ceas& c) : Produs(c), firma(c.firma), material_curea(c.material_curea), an_fabricatie(c.an_fabricatie) {
    cout << "Constructor copiere Ceas apelat.\n";
}

Ceas& Ceas::operator=(const Ceas& c) {
    if (this == &c) return *this;

    Produs::operator=(c);
    this->firma = c.firma;
    this->material_curea = c.material_curea;
    this->an_fabricatie = c.an_fabricatie;

    return *this;
}


class SmartWatch : public   Ceas {
private:
    string sistem_de_operare;
public:
    SmartWatch(int id=0, const string& nume="Nimic", float pret=0.0, int cantitate_stoc=0, const string& firma="Nimic",
        const string& material_curea="Nimic", int an_fabricatie=0, const string& sistem_de_operare="Nimic");

    SmartWatch(const SmartWatch& c);
    SmartWatch& operator=(const SmartWatch& c);

    void afisare(ostream& out) const override {
        out << "[SMARTWATCH] ";
        Produs::afisare(out);
        out << " -> Detalii: Firma " << firma << ", Curea " << material_curea << ", Sistem de operare: " << sistem_de_operare<<"\n";
    }
};

SmartWatch::SmartWatch(int id, const string& nume, float pret, int cantitate_stoc, const string& firma, const string& material_curea, int an_fabricatie, const string& sistem_de_operare)
    :Ceas(id, nume, pret, cantitate_stoc, firma, material_curea, an_fabricatie), sistem_de_operare(sistem_de_operare)
{
    cout<< "Un nou SmartWatch marca " << this->firma << " a fost adaugat in depozit.\n"; //folosim firma pt ca am scris protected in Ceas si am pus trimis stringurile prin referinta ca sa nu mai facem copii
}

SmartWatch::SmartWatch(const SmartWatch& c)
    : Ceas(c), sistem_de_operare(c.sistem_de_operare) {
    cout << "Constructor copiere SmartWatch apelat.\n";
}

SmartWatch& SmartWatch::operator=(const SmartWatch& c) {
    if (this == &c) return *this;

    Ceas::operator=(c);
    this->sistem_de_operare = c.sistem_de_operare;

    return *this;
}

class Bijuterie : public Produs{
protected:
    string tip_metal;
    int nr_karate;
    float greutate;
public:
    Bijuterie(int id=0, const string& nume="Nimic", float pret=0.0, int cantitate_stoc=0, const string& tip_metal="Nimic", int nr_karate=0, float greutate=0);

    virtual int luni_garantie() const override = 0;

    Bijuterie(const Bijuterie& b);
    Bijuterie& operator=(const Bijuterie& b);
};

Bijuterie::Bijuterie(int id, const string& nume, float pret, int cantitate_stoc, const string& tip_metal, int nr_karate, float greutate)
    :Produs(id, nume, pret, cantitate_stoc), tip_metal(tip_metal), nr_karate(nr_karate), greutate(greutate) {
    cout<<"O bijuterie de " << this->tip_metal << " a fost adaugata in depozit.\n";
}

Bijuterie::Bijuterie(const Bijuterie& b) : Produs(b), tip_metal(b.tip_metal), nr_karate(b.nr_karate), greutate(b.greutate) {
    cout<<"Constructor copiere Bijuterie apelat.\n";
}

Bijuterie& Bijuterie::operator=(const Bijuterie& b) {
    if (this == &b) return *this;
    Produs::operator=(b);
    this->tip_metal = b.tip_metal;
    this->nr_karate = b.nr_karate;
    this->greutate = b.greutate;
    return *this;
}



class Bratara : public Bijuterie {
private:
    float lungime;
public:
    Bratara(int id=0, const string& nume="Nimic", float pret=0.0, int cantitate_stoc=0,
        const string& tip_metal="Nimic", int nr_karate=0, float greutate=0, float lungime=0.0);

    int luni_garantie() const override {
        return 36;
    }

    Bratara(const Bratara& b);
    Bratara& operator=(const Bratara& b);
    void afisare(ostream& out) const override {
        out << "[BRATARA] ";
        Produs::afisare(out);
        out << " -> Detalii: Metal " << tip_metal << " (" << nr_karate << "k), " << greutate << "g, Lungime " << lungime << "cm"<<"\n";
    }
};

Bratara::Bratara(int id, const string& nume, float pret, int cantitate_stoc, const string& tip_metal, int nr_karate, float greutate, float lungime)
    :Bijuterie(id, nume, pret, cantitate_stoc, tip_metal, nr_karate, greutate), lungime(lungime) {
    cout<<"O bratara de "<< this->tip_metal << " a fost adaugata in depozit.\n";
}

Bratara::Bratara(const Bratara& b) : Bijuterie(b), lungime(b.lungime) {
    cout << "Constructor copiere Bratara apelat.\n";
}

Bratara& Bratara::operator=(const Bratara& b) {
    if (this == &b) return *this;

    Bijuterie::operator=(b); // Trimitem datele catre parintele Bijuterie
    this->lungime = b.lungime;

    return *this;
}

template <typename T>
class Gestiune {
private:
    vector<T> elemente;
public:
    void adauga(T obiect) {
        elemente.push_back(obiect);
    }

    int get_numar_elemente() const {
        return elemente.size();
    }
    const vector<T>& get_elemente() const {
        return elemente;
    }
};


//meniu interactiv

void uiMeniu() {
    cout << "\n==================================================\n";
    cout << "     SISTEM MANAGEMENT E-COMMERCE & CURIERAT      \n";
    cout << "==================================================\n";

    cout << "\n--- SECTIUNE ADMINISTRATOR ---\n";
    cout << " 1-> Citire si adaugare a N produse in depozit\n";
    cout << " 2-> Afisare catalog produse din depozit\n";

    cout << "\n--- SECTIUNE CLIENT ---\n";
    cout << " 3. Creare comanda noua\n";

    cout << "\n--- SECTIUNE CURIER ---\n";
    cout << " 4. Afisare toate comenzile preluate\n";
    cout << " 5. Actualizare stare comanda\n";
    cout << " 6. Generare raport vamal (Comenzi Internationale)\n";

    cout << "\n==================================================\n";
    cout << " 0. Eliberare memorie si Iesire din program\n";
    cout << "==================================================\n";
}

void meniu() {
    bool stop=false;
    int opt;
    Gestiune<Produs*> depozit;

    while (stop==false) {
        uiMeniu();
        cout << "\nIntroduceti optiunea dorita: ";
        cin >> opt;

        switch (opt) {
            case 1: {
                int n;
                cout<<"Cate produse doriti sa introduceti in depozit?\n";
                cin>>n;

                for (int i=0; i<n; i++) {
                    cout << "Alegeti tipul produsului:\n";
                    cout << "1. Ceas | 2. SmartWatch | 3. Bratara\n";
                    cout << "Optiune tip (1-3): ";
                    int tip;
                    cin >> tip;
                    if (tip < 1 || tip > 3) {
                        cout << "[EROARE]: Optiune invalida! Introduceti doar 1, 2 sau 3.\n";
                        i--;
                        continue;
                    }

                    int id, stoc;
                    string nume;
                    float pret;
                    cout << "ID Produs: "; cin >> id;
                    cout << "Nume Produs: ";
                    cin.ignore();
                    getline(cin, nume);

                    bool pret_valid = false;
                    while (pret_valid == false) {
                        cout << "Pret (RON): ";
                        cin >> pret;

                        try {
                            if (pret <= 0) {
                                throw runtime_error("Pretul trebuie sa fie un numar strict pozitiv (> 0 RON)!");
                            }
                            // Daca am ajuns aici, inseamna ca pretul e corect
                            pret_valid = true;
                        }
                        catch (const runtime_error& e) {
                            cout << "\n[EROARE DE INTRARE]: " << e.what() << "\n";
                            cout << "Va rugam sa introduceti din nou o valoare valida pentru pret.\n\n";
                        }
                    }

                    bool stoc_valid = false;
                    while (stoc_valid == false) {
                        cout << "Cantitate Stoc: ";
                        cin >> stoc;

                        try {
                            if (stoc < 0) {
                                throw runtime_error("Stocul nu poate fi negativ! Introduceti 0 sau o valoare mai mare.");
                            }
                            // Daca stocul e >= 0, este valid
                            stoc_valid = true;
                        }
                        catch (const runtime_error& e) {
                            cout << "\n[EROARE DE INTRARE]: " << e.what() << "\n";
                            cout << "Va rugam sa introduceti din nou o cantitate corecta.\n";
                        }
                    }

                    if (tip == 1) {
                        string firma, curea; int an;
                        cout << "Firma producatoare: "; cin.ignore(); getline(cin, firma);
                        cout << "Material curea: "; getline(cin, curea);
                        cout << "An fabricatie: "; cin >> an;

                        depozit.adauga(new Ceas(id, nume, pret, stoc, firma, curea, an));
                    }
                    else if (tip == 2) {
                        string firma, curea, os; int an;
                        cout << "Firma producatoare: "; cin.ignore(); getline(cin, firma);
                        cout << "Material curea: "; getline(cin, curea);
                        cout << "An fabricatie: "; cin >> an;
                        cout << "Sistem de operare: "; cin.ignore(); getline(cin, os);

                        depozit.adauga(new SmartWatch(id, nume, pret, stoc, firma, curea, an, os));
                    }
                    else if (tip == 3) {
                        string metal; int karate; float greutate, lungime;
                        cout << "Tip metal: "; cin.ignore(); getline(cin, metal);
                        cout << "Numar karate: "; cin >> karate;
                        cout << "Greutate (grame): "; cin >> greutate;
                        cout << "Lungime bratara (cm): "; cin >> lungime;

                        depozit.adauga(new Bratara(id, nume, pret, stoc, metal, karate, greutate, lungime));
                    }

                }
                break;
            }
            case 2: {
                cout << "\n==================================================\n";
                cout << "            CATALOG PRODUSE DIN DEPOZIT           \n";
                cout << "==================================================\n";
                if (depozit.get_numar_elemente() == 0) {
                    cout << " Depozitul este gol! Va rugam sa adaugati produse de la optiunea 1.\n";
                }
                else {
                    int index = 1;
                    for (const Produs* p : depozit.get_elemente()) {
                        cout << "[" << index << "] ";

                        cout << *p;
                        cout << "    -> Garantie: " << p->luni_garantie() << " luni\n";
                        cout << "--------------------------------------------------\n";

                        index++;
                    }
                }
                cout << "==================================================\n";
                break;
            }
            case 3: {
                cout << "\n==================================================\n";
                cout << "               CREARE COMANDA NOUA                \n";
                cout << "==================================================\n";

                if (depozit.get_numar_elemente() == 0) {
                    cout << "[EROARE]: Depozitul este gol! Nu se poate crea o comanda.\n";
                    break;
                }
                cout << "Ce tip de comanda doriti sa plasati?\n";
                bool tip_valid=false;
                int tip_comanda;
                while (tip_valid==false) {
                    cout << "1. Comanda Standard | 2. Comanda Firma | 3. Comanda Internationala\n";
                    cout << "Optiune (1-3): ";
                    cin >> tip_comanda;
                    if (tip_comanda >= 1 && tip_comanda <= 3) {
                        tip_valid=true;
                    }
                    else {
                        cout << "[EROARE]: Optiune invalida! Introduceti doar 1, 2 sau 3.\n";
                    }
                }

                static int contor_awb = 1000;
                int numar_awb = ++contor_awb;

                cout << "Se genereaza comanda cu AWB-ul: " << numar_awb << "...\n";

                Comanda* comanda_noua = nullptr;

                if (tip_comanda == 1) {
                    comanda_noua = new Comanda({}, numar_awb);
                }
                else if (tip_comanda == 2) {
                    string cui;
                    cout << "Introduceti CUI-ul Firmei: ";
                    cin >> cui;
                    comanda_noua = new ComandaFirma({}, numar_awb, 0.0, cui);
                }
                else if (tip_comanda == 3) {
                    string tara;
                    string moneda;
                    cout << "Tara destinatie: ";
                    cin >> tara;
                    cout << "Moneda: ";
                    cin >> moneda;
                    comanda_noua = new ComandaInternationala({}, numar_awb,0.0, tara, moneda);
                }

                int nr;
                cout << "\nCate produse doriti sa adaugati in comanda? ";
                cin >> nr;
                auto elemente_depozit = depozit.get_elemente();

                for (int i = 0; i < nr; i++) {
                    cout << "\n=== CATALOG PRODUSE DISPONIBILE ===\n";
                    int index_afisare = 0;
                    for (const Produs* p : depozit.get_elemente()) {
                        cout << "[" << index_afisare << "] ";
                        cout << *p;
                        cout << "--------------------------------------------\n";

                        index_afisare++;
                    }
                    cout << "Introduceti indexul produsului dorit: ";
                    int index;
                    cin >> index;

                    if (index >= 0 && index < elemente_depozit.size()) {
                        Produs* produs_ales = elemente_depozit[index];

                        if (produs_ales->esteInStoc()) {
                            // Produsul este adaugat, iar stocul sau SCADE instant in memorie!
                            comanda_noua->adaugare_produs(*produs_ales);
                        }
                        else {
                            cout << "[EROARE]: Ne pare rau, produsul acesta are stoc 0! Alegeti alt index.\n";
                            i--;
                        }
                    }
                    else {
                        cout << "[EROARE]: Index inexistent! Introduceti un numar valid.\n";
                        i--;
                    }
                }
                comanda_noua->afisare_comanda();
                string cod_reducere;
                cout<<"Aveti un cod de reducere? Introduceti codul sau tastati 'Nu'.\n";
                cin>>cod_reducere;
                if (cod_reducere != "Nu" && cod_reducere != "nu") {
                    comanda_noua->validare_cod(cod_reducere);
                }

                float pret_final = comanda_noua->pret_total();

                if (pret_final>0) {
                    Curier::getInstance()->adaugare_comanda(comanda_noua);
                    cout << "[SUCCES]: Comanda a fost trimisa catre curier!\n";
                }
                else {
                    cout<<"Comanda nu contine produse deci este anulata!";
                    comanda_noua->restabileste_stoc();
                    delete comanda_noua;
                }
                break;
            }
            case 4: {
                Curier::getInstance()->afisare_comenzi();
                break;
            }
            case 5: {
                int awb_cautat;
                cout << "Introduceti AWB-ul comenzii: ";
                cin >> awb_cautat;

                cout << "Alegeti noua stare a livrarii:\n";
                cout << "1. In Asteptare | 2. In Depozit | 3. Expediata | 4. Livrata\n";
                cout << "Optiune (1-4): ";

                int opt_stare;
                cin >> opt_stare;

                StareComanda stare_aleasa;
                if (opt_stare == 1) stare_aleasa = StareComanda::IN_ASTEPTARE;
                else if (opt_stare == 2) stare_aleasa = StareComanda::IN_DEPOZIT;
                else if (opt_stare == 3) stare_aleasa = StareComanda::EXPEDIATA;
                else if (opt_stare == 4) stare_aleasa = StareComanda::LIVRATA;
                else {
                    cout << "[EROARE]: Optiune invalida!\n";
                    break;
                }

                try {
                    Curier::getInstance()->actualizeaza_stare_comanda(awb_cautat, stare_aleasa);
                }
                catch (const exception& e) {
                    cout << e.what() << "\n";
                }

                break;
            }
            case 6:
                Curier::getInstance()->afisare_raport_vamal();
                break;
            case 0: {
                Curier::distruge_instanta();
                for (Produs* p : depozit.get_elemente()) {
                    delete p;
                }
                stop = true;
                cout<<"La revedere!";
                break;
            }
            default:
                cout << "Optiune nevalida! Incearca din nou.\n";
        }
        cout << "\n";
        system("pause");
        system("cls");
    }

}


int main() {
meniu();
return 0;
}




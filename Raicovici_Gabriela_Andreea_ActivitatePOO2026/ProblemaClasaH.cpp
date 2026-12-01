
#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstring>
#include <string>

using namespace std;

class Hotel {
private:
    
    char* denumire;
    float pretNoapte;
    int nrCamere;
    bool arePiscina;
    int nrServicii;
    string* servicii;

    const int id;
    static int contor;

public:

    // 1. Constructor fara parametri
    Hotel() : id(++contor) {
        this->denumire = new char[strlen("Hilton") + 1];
        strcpy(this->denumire, "Hilton");

        this->pretNoapte = 250;
        this->nrCamere = 100;
        this->arePiscina = true;
        this->nrServicii = 0;
        this->servicii = nullptr;
    }

    // 2. Constructor cu toti parametrii
    Hotel(const char* denumire, float pretNoapte,
        int nrCamere, bool arePiscina,
        int nrServicii, string* servicii)
        : id(++contor) {

        this->denumire = new char[strlen(denumire) + 1];
        strcpy(this->denumire, denumire);

        this->pretNoapte = pretNoapte;
        this->nrCamere = nrCamere;
        this->arePiscina = arePiscina;

        this->nrServicii = nrServicii;

        if (nrServicii > 0 && servicii != nullptr) {
            this->servicii = new string[nrServicii];

            for (int i = 0; i < nrServicii; i++) {
                this->servicii[i] = servicii[i];
            }
        }
        else {
            this->nrServicii = 0;
            this->servicii = nullptr;
        }
    }

    // 3. Constructor de copiere
    Hotel(const Hotel& h) : id(++contor) {

        this->denumire = new char[strlen(h.denumire) + 1];
        strcpy(this->denumire, h.denumire);

        this->pretNoapte = h.pretNoapte;
        this->nrCamere = h.nrCamere;
        this->arePiscina = h.arePiscina;
        this->nrServicii = h.nrServicii;

        if (h.nrServicii > 0) {
            this->servicii = new string[h.nrServicii];

            for (int i = 0; i < h.nrServicii; i++) {
                this->servicii[i] = h.servicii[i];
            }
        }
        else {
            this->servicii = nullptr;
        }
    }

    // 4. Destructor
    ~Hotel() {
        if (this->denumire != nullptr) {
            delete[] this->denumire;
        }

        if (this->servicii != nullptr) {
            delete[] this->servicii;
        }
    }

    // 5. Metode GET

    const char* getDenumire() const {
        return this->denumire;
    }

    float getPretNoapte() const {
        return this->pretNoapte;
    }

    int getNrCamere() const {
        return this->nrCamere;
    }

    bool getArePiscina() const {
        return this->arePiscina;
    }

    int getNrServicii() const {
        return this->nrServicii;
    }

    const string* getServicii() const {
        return this->servicii;
    }

    int getId() const {
        return this->id;
    }

    static int getContor() {
        return contor;
    }

    // 6. Metode SET

    void setDenumire(const char* denumire) {
        if (denumire != nullptr && strlen(denumire) > 0) {

            char* copie = new char[strlen(denumire) + 1];
            strcpy(copie, denumire);

            delete[] this->denumire;
            this->denumire = copie;
        }
    }

    void setPretNoapte(float pretNoapte) {
        if (pretNoapte > 0) {
            this->pretNoapte = pretNoapte;
        }
    }

    void setNrCamere(int nrCamere) {
        if (nrCamere > 0) {
            this->nrCamere = nrCamere;
        }
    }

    void setArePiscina(bool arePiscina) {
        this->arePiscina = arePiscina;
    }

    void setServicii(int nrServicii, const string* servicii) {

        if (nrServicii > 0 && servicii != nullptr) {

            string* copie = new string[nrServicii];

            for (int i = 0; i < nrServicii; i++) {
                copie[i] = servicii[i];
            }

            delete[] this->servicii;

            this->nrServicii = nrServicii;
            this->servicii = copie;
        }
        else if (nrServicii == 0) {
            delete[] this->servicii;

            this->nrServicii = 0;
            this->servicii = nullptr;
        }
    }

    // 7. Metoda de afisare
    void afisare() const {
        cout << "ID: " << this->id << endl;
        cout << "Denumire: " << this->denumire << endl;
        cout << "Pret pe noapte: " << this->pretNoapte << endl;
        cout << "Numar camere: " << this->nrCamere << endl;
        cout << "Are piscina: " << (this->arePiscina ? "Da" : "Nu") << endl;
        cout << "Numar servicii: " << this->nrServicii << endl;

        cout << "Servicii: ";

        for (int i = 0; i < this->nrServicii; i++) {
            cout << this->servicii[i] << " ";
        }

        cout << endl;
    }

    // 8. Supraincarcarea operatorului =
    Hotel& operator=(const Hotel& h) {

        if (this != &h) {

            this->setDenumire(h.denumire);

            this->pretNoapte = h.pretNoapte;
            this->nrCamere = h.nrCamere;
            this->arePiscina = h.arePiscina;

            this->setServicii(h.nrServicii, h.servicii);
        }

        return *this;
    }

    // 9. Supraincarcarea operatorului <<
    friend ostream& operator<<(ostream& out, const Hotel& h) {

        out << "ID: " << h.id << endl;
        out << "Denumire: " << h.denumire << endl;
        out << "Pret pe noapte: " << h.pretNoapte << endl;
        out << "Numar camere: " << h.nrCamere << endl;
        out << "Are piscina: " << (h.arePiscina ? "Da" : "Nu") << endl;
        out << "Numar servicii: " << h.nrServicii << endl;

        out << "Servicii: ";

        for (int i = 0; i < h.nrServicii; i++) {
            out << h.servicii[i] << " ";
        }

        out << endl;

        return out;
    }
};

// Initializarea atributului static
int Hotel::contor = 0;

int main() {

    // Testare constructor fara parametri
    Hotel h1;

    cout << "HOTEL 1" << endl;
    h1.afisare();

    cout << endl;

    // Testare constructor cu parametri
    string servicii[] = { "Spa", "Mic dejun", "Parcare" };

    Hotel h2("Marriott", 450, 200, true, 3, servicii);

    cout << "HOTEL 2" << endl;
    h2.afisare();

    cout << endl;

    // Testare constructor de copiere
    Hotel h3(h2);

    cout << "HOTEL 3" << endl;
    h3.afisare();

    cout << endl;

    // Testare metode SET
    h1.setDenumire("Radisson");
    h1.setPretNoapte(350);
    h1.setNrCamere(150);
    h1.setArePiscina(false);

    string serviciiNoi[] = { "Restaurant", "Sala fitness" };
    h1.setServicii(2, serviciiNoi);

    // Testare metode GET
    cout << "Denumire: " << h1.getDenumire() << endl;
    cout << "Pret: " << h1.getPretNoapte() << endl;
    cout << "Numar camere: " << h1.getNrCamere() << endl;
    cout << "Are piscina: " << h1.getArePiscina() << endl;
    cout << "ID: " << h1.getId() << endl;
    cout << "Numar servicii: " << h1.getNrServicii() << endl;

    for (int i = 0; i < h1.getNrServicii(); i++) {
        cout << h1.getServicii()[i] << endl;
    }

    cout << endl;

    // Testare operator =
    h1 = h2;

    cout << "HOTEL 1 dupa atribuire" << endl;
    h1.afisare();

    cout << endl;

    // Testare operator <<
    cout << h2 << endl;

    // Testare atribut static
    cout << "Numar hoteluri create: "
        << Hotel::getContor() << endl;

    return 0;
}
